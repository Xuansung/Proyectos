#ifndef CLIENT_H
#define CLIENT_H

#include <QDialog>
#include <QTcpSocket>
#include <QImage>
#include <QList>
#include "task.h" 

/**
 * @brief Struct to hold basic information about simulations for listing purposes
 */
struct SimulationInfo {
    int id;
    QString name;
    QString date;
    int num_tasks;
};

namespace Ui { class Client; }

class Client : public QDialog {
    Q_OBJECT

public:
    explicit Client(QWidget *parent = nullptr);
    ~Client();

private slots:
    void connectToServer();
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void displayError(QAbstractSocket::SocketError socketError);
    void enableConnectButton();
    
    // Logic slots
    void requestSimulationsList();
    void requestSelectedSimulation();
    void applyFilters();
    
    // Interface slots
    void on_btnBeginSimulation_clicked();
    void on_btnChangeColors_clicked();
    void on_spinX_valueChanged(int value);
    void on_btnAddLocalTask_clicked();
    void on_btnClearTasks_clicked();
    void on_btnSaveSimulation_clicked();
    void on_spinHideTask_valueChanged(int id);
    void on_btnClearFilters_clicked();
    void on_btnDeleteSimulation_clicked();


private:
    Ui::Client *ui;
    QTcpSocket *tcpSocket; 
    QList<SimulationInfo> simulations;
    QList<Task> currentTasks; 
    int selectedSimulationIndex;
    Simulation lastSimulation;

    // Extra helper functions
    void processJsonLine(const QByteArray &line);
    void handleSimulationsListResponse(const QJsonObject &response);
    void handleSimulationDataResponse(const QJsonObject &response);
    void sendJsonRequest(const QJsonObject &request);
    QString imageToBase64(const QImage &img);
    void ShowResultSimulation(const Simulation &res); 
};

#endif // CLIENT_H