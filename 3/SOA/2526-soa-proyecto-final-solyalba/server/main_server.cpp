#include <QCoreApplication>
#include <QCommandLineParser>
#include <QDebug>
#include <QNetworkInterface>

#include "simulationserver.h"
#include "core/bbdd.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // Application metadata
    QCoreApplication::setApplicationName("Cheddar TCP Server");
    QCoreApplication::setApplicationVersion("1.0");

    // Command line parser to configure server parameters
    QCommandLineParser parser;
    parser.setApplicationDescription("TCP server to simulate task scheduling using Cheddar.");
    parser.addHelpOption();
    parser.addVersionOption();

    // TCP port configuration option
    QCommandLineOption portOption(
        QStringList() << "p" << "port",
        "TCP port where the server will listen.",
        "port",
        "4242"
        );

    parser.addOption(portOption);
    parser.process(app);

    // Validate port argument
    bool validPort = false;
    const quint16 port = parser.value(portOption).toUShort(&validPort);

    if (!validPort || port == 0) {
        qCritical() << "Invalid port:" << parser.value(portOption);
        return 1;
    }

    // Initialize database layer
    BBDD database;

    if (!database.initDatabase("simulations.db")) {
        qCritical() << "Could not open the database:"
                    << database.getError();
        return 1;
    }

    // Create tables if they do not exist
    if (!database.confDatabase()) {
        qCritical() << "Could not create the tables:"
                    << database.getError();
        return 1;
    }

    qInfo() << "Database initialized correctly";

    // Create and start TCP simulation server
    SimulationServer server(&database);

    if (!server.start(port)) {
        qCritical() << "Could not start the server";
        return 1;
    }

    qInfo() << "Server started on port" << port;

    const QHostAddress &localhost = QHostAddress(QHostAddress::LocalHost); // to obtain server's IP addresses
    for (const QHostAddress &address: QNetworkInterface::allAddresses()) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && address != localhost) {
            qInfo() << "Server IP:" << address.toString();
        }
    }

    // Start Qt event loop (keeps server running)
    return app.exec();
}
