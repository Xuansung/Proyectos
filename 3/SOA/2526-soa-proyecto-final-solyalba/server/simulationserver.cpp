#include "simulationserver.h"
#include "core/bbdd.h"
#include "core/task.h"

#include <QHostAddress>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QJsonArray>
#include <QImage>
#include <QDate>
#include <QTime>
#include <QBuffer>

namespace {

// Check if a JSON field exists and cointains a non-empty string
bool hasNonEmptyString(const QJsonObject &object, const QString &key)
{
    return object.contains(key)
    && object.value(key).isString()
        && !object.value(key).toString().trimmed().isEmpty();
}

// Check if a JSON field contains a valid positive integer
bool hasPositiveInteger(const QJsonObject &object, const QString &key)
{
    return object.contains(key)
    && object.value(key).isDouble()
        && object.value(key).toInt() > 0;
}

// Converts algorithm enum to string for JSON communication
QString algorithmToString(Algorithm algorithm)
{
    switch (algorithm) {
    case Algorithm::RateMonotonic:
        return "RM";
    case Algorithm::EarliestDeadlineFirst:
        return "EDF";
    case Algorithm::LeastLaxityFirst:
        return "LLF";
    case Algorithm::DeadlineMonotonic:
        return "DM";
    }

    return "UNKNOWN";
}

// Converts string received from client into algorithm enum
Algorithm algorithmFromString(const QString &text, bool &ok)
{
    const QString value = text.trimmed().toUpper();

    ok = true;

    if (value == "RM" || value == "RATE_MONOTONIC") {
        return Algorithm::RateMonotonic;
    }

    if (value == "EDF" || value == "EARLIEST_DEADLINE_FIRST") {
        return Algorithm::EarliestDeadlineFirst;
    }

    if (value == "LLF" || value == "LEAST_LAXITY_FIRST") {
        return Algorithm::LeastLaxityFirst;
    }

    if (value == "DM" || value == "DEADLINE_MONOTONIC") {
        return Algorithm::DeadlineMonotonic;
    }

    ok = false;
    return Algorithm::RateMonotonic;
}

// Decodes a base64 image into QImage (used for receiving plots from client)
bool loadImageFromBase64(const QString &imageBase64, QImage &image)
{
    QString cleanBase64 = imageBase64.trimmed();

    // Accept raw base64 and data URL format.
    if (cleanBase64.startsWith("data:")) {
        const int commaPosition = cleanBase64.indexOf(',');

        if (commaPosition == -1) {
            return false;
        }

        cleanBase64 = cleanBase64.mid(commaPosition + 1);
    }

    const QByteArray imageData = QByteArray::fromBase64(cleanBase64.toUtf8());

    if (imageData.isEmpty()) {
        return false;
    }

    // The client sends plot screenshots as PNG images.
    return image.loadFromData(imageData, "PNG");
}

// Creates dummy tasks when only task count is provided by client
QList<Task> createPlaceholderTasks(int taskCount)
{
    QList<Task> tasks;

    for (int i = 1; i <= taskCount; ++i) {
        tasks.append(Task(i, QString("task_%1").arg(i), 0, 0, 0));
    }

    return tasks;
}

// Encodes QImage into base64 PNG (used for sending images to client)
QString imageToBase64Png(const QImage &image)
{
    QByteArray imageData;
    QBuffer buffer(&imageData);
    buffer.open(QIODevice::WriteOnly);

    if (!image.save(&buffer, "PNG")) {
        return QString();
    }

    return QString::fromUtf8(imageData.toBase64());
}

} // namespace

// Initializes server and connects signal for incoming connections
SimulationServer::SimulationServer(BBDD *database, QObject *parent)
    : QObject(parent), database_(database)
{
    if (database_ == nullptr) {
        qWarning() << "Server started without a valid database";
    }

    // Triggered every time a client tries to connect to the server.
    connect(&server_,
            &QTcpServer::newConnection,
            this,
            &SimulationServer::onNewConnection);
}

// Starts TCP server and begins listening on given port
// Returns false if server cannot be started
bool SimulationServer::start(quint16 port)
{
    const bool ok = server_.listen(QHostAddress::Any, port);

    if (!ok) {
        qCritical() << "Could not start the server:"
                    << server_.errorString();
        return false;
    }

    qInfo() << "Server listening on port" << port;
    return true;
}

// Handles new client connections. Sends welcome message and connects socket
// signals
void SimulationServer::onNewConnection()
{
    while (server_.hasPendingConnections()) {
        QTcpSocket *clientSocket = server_.nextPendingConnection();

        qInfo() << "Connection from"
                << clientSocket->peerAddress().toString()
                << "port"
                << clientSocket->peerPort();

        // Send a small welcome message to verify that the TCP connection works.
        clientSocket->write("Server connected successfully\n");
        clientSocket->flush();

        // Triggered when the client sends data to the server.
        connect(clientSocket,
                &QTcpSocket::readyRead,
                this,
                &SimulationServer::onReadyRead);

        // Triggered when the client closes the TCP connection.
        connect(clientSocket,
                &QTcpSocket::disconnected,
                this,
                &SimulationServer::onClientDisconnected);
    }
}


// Cleans up socket when client disconnects
void SimulationServer::onClientDisconnected()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket *>(sender());

    if (clientSocket == nullptr) {
        return;
    }

    qInfo() << "Client disconnected from"
            << clientSocket->peerAddress().toString()
            << "port"
            << clientSocket->peerPort();

    // Delete the socket safely after the disconnection has been handled.
    clientSocket->deleteLater();
}

// Reads incoming data line by line (each line is a JSON request)
void SimulationServer::onReadyRead()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket *>(sender());

    if (clientSocket == nullptr) {
        return;
    }

    // Each request must be sent as one JSON line.
    while (clientSocket->canReadLine()) {
        const QByteArray line = clientSocket->readLine().trimmed();

        if (!line.isEmpty()) {
            processJsonLine(clientSocket, line);
        }
    }
}


// Main request dispatcher. Parses JSON messages and executes the requested action
// (ping, list_simulations, delete, get, save, ...)
void SimulationServer::processJsonLine(QTcpSocket *clientSocket, const QByteArray &line)
{
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(line, &parseError);

    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        sendError(clientSocket, "JSON inválido");
        return;
    }

    const QJsonObject request = document.object();
    const QString action = request.value("action").toString();

    qInfo() << "Action received:" << action;

    // Basic health-check request used to test the TCP protocol.
    if (action == "ping") {
        QJsonObject response;
        response["status"] = "ok";
        response["message"] = "pong";
        sendJson(clientSocket, response);
        return;
    }

    // Returns list of stored simulations
    if (action == "list_simulations") {
        if (database_ == nullptr) {
            sendError(clientSocket, "The database is not available");
            return;
        }

        const QList<Simulation> simulations = database_->getSimulationList();

        QJsonArray simulationArray;

        for (const Simulation &simulation : simulations) {
            QJsonObject item;
            item["id"] = simulation.id();
            item["name"] = simulation.name();
            item["algorithm"] = algorithmToString(simulation.algorithm());
            item["date"] = simulation.date().toString(Qt::ISODate);
            item["num_tasks"] = simulation.ntask();
            simulationArray.append(item);
        }

        QJsonObject response;
        response["status"] = "ok";
        response["action"] = action;
        response["simulations"] = simulationArray;
        sendJson(clientSocket, response);
        return;
    }

    // Deletes a simulation from the database using its ID
    if (action == "delete_simulation") {
        const QJsonValue idValue = request.value("id");

        // This action needs a positive simulation id.
        if (!idValue.isDouble() || idValue.toInt() <= 0) {
            sendError(clientSocket, "The action requires a valid id");
            return;
        }

        if (database_ == nullptr) {
            sendError(clientSocket, "The database is not available");
            return;
        }

        const int id = idValue.toInt();

        if (!database_->deleteSimulation(id)) {
            sendError(clientSocket, "Could not delete the simulation: " + database_->getError());
            return;
        }

        QJsonObject response;
        response["status"] = "ok";
        response["action"] = action;
        response["id"] = id;
        response["message"] = "Simulation deleted successfully";
        sendJson(clientSocket, response);
        return;
    }

    // Loads full simulation data including image and timeline
    if (action == "get_simulation") {
        const QJsonValue idValue = request.value("id");

        // This action needs a positive simulation id.
        if (!idValue.isDouble() || idValue.toInt() <= 0) {
            sendError(clientSocket, "The action requires a valid id");
            return;
        }

        if (database_ == nullptr) {
            sendError(clientSocket, "The database is not available");
            return;
        }

        const int id = idValue.toInt();

        Simulation simulation;
        QList<Task> tasks;

        if (!database_->loadSimulation(id, simulation, tasks)) {
            sendError(clientSocket, "Could not load the simulation: " + database_->getError());
            return;
        }

        const QString imageBase64 = imageToBase64Png(simulation.image());

        if (imageBase64.isEmpty()) {
            sendError(clientSocket, "Could not convert the simulation image");
            return;
        }

        QJsonObject response;
        response["status"] = "ok";
        response["action"] = action;
        response["id"] = id;
        response["name"] = simulation.name();
        response["algorithm"] = algorithmToString(simulation.algorithm());
        response["schedulable"] = simulation.schedulable();
        response["utilization"] = simulation.utilization_factor();
        response["task_count"] = tasks.size();
        response["image_base64"] = imageBase64;

        sendJson(clientSocket, response);
        return;
    }

    // Stores a new simulation in the database with metadata and image
    if (action == "save_simulation") {
        if (database_ == nullptr) {
            sendError(clientSocket, "The database is not available");
            return;
        }

        if (!hasNonEmptyString(request, "name")) {
            sendError(clientSocket, "The simulation requires a valid name");
            return;
        }

        if (!hasNonEmptyString(request, "algorithm")) {
            sendError(clientSocket, "The simulation requires a valid algorithm");
            return;
        }

        if (!hasPositiveInteger(request, "task_count")) {
            sendError(clientSocket, "The simulation requires a valid task count");
            return;
        }

        bool algorithmOk = false;
        Algorithm algorithm = algorithmFromString(request.value("algorithm").toString(), algorithmOk);
        if (!algorithmOk) {
            sendError(clientSocket, "The simulation requires a valid algorithm");
            return;
        }

        QImage image;
        if (request.contains("image")) {
            if (!loadImageFromBase64(request.value("image").toString(), image)) {
                sendError(clientSocket, "Could not decode the simulation image");
                return;
            }
        }
        Simulation simulation;
        simulation.setName(request.value("name").toString());
        simulation.setAlgorithm(algorithm);
        simulation.setSchedulable(request.value("schedulable").toBool());
        simulation.setUtilization(request.value("utilization").toDouble());
        simulation.setImage(image);

        const int taskCount = request.value("task_count").toInt();
        QList<Task> tasks = createPlaceholderTasks(taskCount);
        int newId = -1;
        if (!database_->insertSimulation(simulation,tasks,QDate::currentDate(),QTime::currentTime(), newId)) {
            sendError(clientSocket, "Could not save the simulation: " + database_->getError());
            return;
        }
        QJsonObject response;
        response["status"] = "ok";
        response["action"] = action;
        response["id"] = newId;
        response["message"] = "Simulation saved successfully";
        sendJson(clientSocket, response);
        return;
    }

    // Handles unknown actions
    sendError(clientSocket, "Action not supported");
}

// Serializes a JSON object and sends it over TCP
void SimulationServer::sendJson(QTcpSocket *clientSocket, const QJsonObject &response)
{
    const QJsonDocument document(response);
    const QByteArray data = document.toJson(QJsonDocument::Compact) + "\n";

    clientSocket->write(data);
    clientSocket->flush();
}

// Sends standardized error response to client
void SimulationServer::sendError(QTcpSocket *clientSocket, const QString &message)
{
    QJsonObject response;
    response["status"] = "error";
    response["message"] = message;

    sendJson(clientSocket, response);
}

// Sends placeholder response for unimplemented features
void SimulationServer::sendPendingAction(QTcpSocket *clientSocket,
                                         const QString &action,
                                         int id)
{
    QJsonObject response;
    response["status"] = "pending";
    response["action"] = action;
    response["message"] = "Action recognized; integration with DB pending";

    if (id > 0) {
        response["id"] = id;
    }

    sendJson(clientSocket, response);
}
