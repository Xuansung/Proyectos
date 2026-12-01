#ifndef SIMULATIONSERVER_H
#define SIMULATIONSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonObject>
#include <QString>

class BBDD;

// TCP server that handles client requests for simulation. It comunicates
// using JSON messages over sockets
class SimulationServer : public QObject
{
    Q_OBJECT

public:
    explicit SimulationServer(BBDD *database, QObject *parent = nullptr);

    // Starts listening on the specified port
    bool start(quint16 port);

private slots:
    // Triggered when a new client connects to the server
    void onNewConnection();

    // Triggered when a client disconnects
    void onClientDisconnected();

    // Triggered when data is available to read from a client
    void onReadyRead();

private:
    // Main TCP server object. It listens for incoming client connections.
    QTcpServer server_;

    // Database layer used to store and load simulations.
    BBDD *database_;

    // Parses one JSON request received from a TCP client.
    void processJsonLine(QTcpSocket *clientSocket, const QByteArray &line);

    // Sends one JSON response followed by a newline.
    void sendJson(QTcpSocket *clientSocket, const QJsonObject &response);

    // Sends a standard error response to the client.
    void sendError(QTcpSocket *clientSocket, const QString &message);

    // Sends a standard pending response for actions not connected to BBDD yet.
    void sendPendingAction(QTcpSocket *clientSocket, const QString &action, int id = -1);
};

#endif // SIMULATIONSERVER_H
