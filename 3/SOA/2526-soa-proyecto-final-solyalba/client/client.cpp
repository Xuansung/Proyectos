#include <QtWidgets>
#include <QtNetwork>
#include <QtGui>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QByteArray>
#include <QColorDialog>

#include "client.h"
#include "ui_client.h"
#include "qcustomplot.h"


/// SIMULATOR FUNCTIONS //

/**
 * @brief Constructor of the Client class. Initializes the UI, sets up signal-slot connections, and configures the TCP socket for communication with the server.
 */
Client::Client(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Client)
    , tcpSocket(new QTcpSocket(this))
    , selectedSimulationIndex(-1)
{
    ui->setupUi(this);

    // Load icons for buttons
    QIcon runIcon(":/icons/run.png");
    QIcon saveIcon(":/icons/save.png"); 
    QIcon colorIcon(":/icons/color.png");

    // ui setup
    ui->hostCombo->setEditable(true);
    ui->hostCombo->addItem(QString("127.0.0.1"));
    
    // IP auto-detection to fill the host combo box with the local IP addresses of the machine, excluding loopback and IPv6 addresses.
    const QList<QHostAddress> ipAddressesList = QNetworkInterface::allAddresses();
    for (const QHostAddress &entry : ipAddressesList) {
        if (!entry.isLoopback() && entry.protocol() == QAbstractSocket::IPv4Protocol) 
            ui->hostCombo->addItem(entry.toString());
    }

    // Set default values and ranges for filters
    ui->filterDateEdit->setDate(QDate::currentDate());
    ui->spinX->setRange(10, 5000);
    ui->spinHideTask->setRange(-1, 50);

    // Simulation buttons connections
    connect(ui->connectButton, &QPushButton::clicked, this, &Client::connectToServer);
    connect(ui->btnRefreshList, &QPushButton::clicked, this, &Client::applyFilters); 
    connect(ui->selectedSimulationButton, &QPushButton::clicked, this, &Client::requestSelectedSimulation);
    connect(ui->btnChangeColors, &QPushButton::clicked, this, &Client::on_btnChangeColors_clicked);
    connect(ui->btnDeleteSimulation, &QPushButton::clicked, this, &Client::on_btnDeleteSimulation_clicked);
    
    // Simulation filters connections
    connect(ui->checkFilterDate, &QCheckBox::toggled, ui->filterDateEdit, &QDateEdit::setEnabled);
    connect(ui->checkFilterDate, &QCheckBox::toggled, this, &Client::applyFilters);
    connect(ui->filterDateEdit, &QDateEdit::dateChanged, this, &Client::applyFilters);
    connect(ui->btnClearFilters, &QPushButton::clicked, this, &Client::on_btnClearFilters_clicked);
    connect(ui->filterTaskSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &Client::applyFilters);

    // Socket
    connect(tcpSocket, &QIODevice::readyRead, this, &Client::onReadyRead);
    connect(tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::errorOccurred), this, &Client::displayError);
    connect(tcpSocket, &QTcpSocket::connected, this, &Client::onConnected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &Client::onDisconnected);

    // Tabs
    connect(ui->tabWidget, &QTabWidget::currentChanged, this, [this](int index){
        if(index == 1 && tcpSocket->state() == QAbstractSocket::ConnectedState) {
            requestSimulationsList();
        }
    });

    // apply icons to buttons and set text to empty if icons are loaded successfully
    if (!runIcon.isNull()) {
        ui->btnBeginSimulation->setIcon(runIcon);
        ui->btnBeginSimulation->setIconSize(QSize(32, 32));
        ui->btnBeginSimulation->setText(""); 
    }

    if (!saveIcon.isNull()) {
        ui->btnSaveSimulation->setIcon(saveIcon);
        ui->btnSaveSimulation->setIconSize(QSize(32, 32));
        ui->btnSaveSimulation->setText("");
    }

    if (!colorIcon.isNull()) {
        ui->btnChangeColors->setIcon(colorIcon);
        ui->btnChangeColors->setIconSize(QSize(32, 32));
        ui->btnChangeColors->setText("");
    }

    ui->hostCombo->setFocus();
}

/**
 * @brief Destructor of the Client class. Closes the TCP socket if it's open and deletes the UI.
 */
Client::~Client() {
    if (tcpSocket) tcpSocket->close();
    delete ui;
}

/**
 * @brief Enables the connect button only when both host and port fields are not empty, ensuring that the user can only attempt to connect when valid connection parameters are provided.
 */
void Client::enableConnectButton() {
    ui->connectButton->setEnabled(!ui->hostCombo->currentText().isEmpty() && !ui->portLineEdit->text().isEmpty());
}

/**
 * @brief Slot triggered when the user clicks the "Connect" button. It attempts to establish a TCP connection to the server using the host and port specified in the UI, and updates the status label accordingly.
 */
void Client::connectToServer() {
    ui->connectButton->setEnabled(false);
    ui->simulationListWidget->clear();
    ui->statusLabel->setText("Connecting...");
    tcpSocket->connectToHost(ui->hostCombo->currentText(), ui->portLineEdit->text().toInt());
}

/**
 * @brief Slot triggered when the TCP connection to the server is successfully established. It updates the status label to indicate that the connection was successful and enables the "Refresh List" button to allow the user to request the list of simulations from the server.
 */
void Client::requestSimulationsList() {
    // Verify that we are connected to the server before trying to request the simulations list
    if (tcpSocket->state() != QAbstractSocket::ConnectedState) {
        ui->statusLabel->setText("Status: Not connected to server!");
        QMessageBox::warning(this, "Error", "You must connect to the server first.");
        return;
    }

    ui->statusLabel->setText("Connected! Requesting simulations list...");
    
    QJsonObject request;
    request["action"] = "list_simulations"; // Send JSON request to the server to get the list of simulations
    sendJsonRequest(request); 
}

/**
 * @brief Requests the details of the currently selected simulation from the server.
 */
void Client::requestSelectedSimulation() {
    QListWidgetItem *item = ui->simulationListWidget->currentItem();
    if (!item) return;

    int realId = item->data(Qt::UserRole).toInt();  // Get the real simulation ID stored in the item data, not just the index in the list
    QJsonObject request; 
    request["action"] = "get_simulation";
    request["id"] = realId;
    
    ui->statusLabel->setText(QString("Requesting simulation ID: %1...").arg(realId));
    sendJsonRequest(request);
}


/**
 * @brief Sends a JSON request to the server by serializing the QJsonObject and writing it to the TCP socket. Each request is sent as a single line of JSON followed by a newline character, which allows the server to read and process each request separately.
 */
void Client::sendJsonRequest(const QJsonObject &request) {
    QJsonDocument doc(request);
    tcpSocket->write(doc.toJson(QJsonDocument::Compact) + "\n");
}

/**
 * @brief Processes a line of JSON received from the server. 
 */
void Client::processJsonLine(const QByteArray &line) {
    QJsonDocument doc = QJsonDocument::fromJson(line);
    if (!doc.isObject()) return; // If the JSON is not an object, we cannot process it, so we just return without doing anything.

    QJsonObject response = doc.object();
    const QString status = response.value("status").toString(); 
    const QString respAction = response.value("action").toString();
    if (status == "error") {
        ui->statusLabel->setText("Error from server: " + response.value("message").toString());
        return;
    }
    if (respAction == "save_simulation" && status == "ok") {
        ui->statusLabel->setText("Simulation saved successfully on server.");
        requestSimulationsList(); // Refresh the simulations list to show the newly saved simulation
        return;
    }
    if (response.contains("simulations")) { // List of simulations response
        handleSimulationsListResponse(response);
    } else if (response.contains("image_base64")) {
        handleSimulationDataResponse(response);
    }
    if (respAction == "delete_simulation" && status == "ok") { // Confirmation of successful deletion of a simulation
        ui->statusLabel->setText("Simulation deleted successfully.");
        
        // Just refresh the whole list from server 
        requestSimulationsList(); 
        return;
    }
}

/**
 * @brief Handles the list of simulations received from the server
 */
void Client::handleSimulationsListResponse(const QJsonObject &response) {
    simulations.clear();
    QJsonArray simsArray = response["simulations"].toArray();

    for (const QJsonValue &value : simsArray) { // For each simulation in the array, we create a SimulationInfo object and fill it with the data from the JSON, then we append it to the simulations list.
        QJsonObject simObj = value.toObject();
        SimulationInfo sim;
        sim.id = simObj["id"].toInt();
        sim.name = simObj["name"].toString();
        sim.date = simObj["date"].toString();
        sim.num_tasks = simObj["num_tasks"].toInt();
        simulations.append(sim);
    }

    // By default, show all when receiving from server
    applyFilters();
}

/**
 * @brief Handles data from a selected simulation from the server
 */
void Client::handleSimulationDataResponse(const QJsonObject &response) {
    QByteArray imageData = QByteArray::fromBase64(response["image_base64"].toString().toLatin1());
    QImage image; // Decode the image data from base64 and display it in the UI
    if (image.loadFromData(imageData)) {
        ui->labelImagenServidor->setPixmap(QPixmap::fromImage(image).scaledToHeight(400, Qt::SmoothTransformation));
        ui->statusLabel->setText("Simulation loaded successfully");
    }
}

/**
 * @brief Applies the filters to the simulation list
 */
void Client::applyFilters() {
    ui->simulationListWidget->clear();
    
    bool useDate = ui->checkFilterDate->isChecked();
    QDate targetDate = ui->filterDateEdit->date();
    int minTasks = ui->filterTaskSpinBox->value();
    
    for (const SimulationInfo &sim : simulations) {
        QDate simDate = QDate::fromString(sim.date, Qt::ISODate);
        
        // Only filter if checkbox is checked
        bool dateCondition = true; 
        if (useDate) {
            dateCondition = (simDate == targetDate);
        }

        // If value is 0, show all
        bool tasksCondition = (sim.num_tasks >= minTasks);

        if (dateCondition && tasksCondition) { // If the simulation meets the filter conditions, we add it to the list widget.
            QListWidgetItem *item = new QListWidgetItem(
                QString("%1 (%2 tasks) [%3]")
                .arg(sim.name)
                .arg(sim.num_tasks)
                .arg(sim.date) 
            );
            item->setData(Qt::UserRole, sim.id); 
            ui->simulationListWidget->addItem(item);
        }
    }
}

/**
 * @brief Displays an error message in the status label when a socket error occurs, and re-enables the connect button to allow the user to attempt to reconnect to the server.
 */
void Client::displayError(QAbstractSocket::SocketError) {
    ui->statusLabel->setText("Error: " + tcpSocket->errorString());
    ui->connectButton->setEnabled(true);
}

/**
 * @brief Shows the scheduling result 
 */
void Client::ShowResultSimulation(const Simulation &res) {
    ui->customPlot->clearPlottables(); // Clear existing bars from the plot to prepare for displaying the new simulation results
    ui->customPlot->clearItems();

    QVector<double> ticks = res.getTimelineTicks();  
    QVector<double> values = res.getTimelineValues();

    int idToHide = ui->spinHideTask->value();

    QVector<double> filteredTicks;
    QVector<double> filteredValues;

    for(int i = 0; i < ticks.size(); ++i) { // Hide task if the id matches the selected
        if (values[i] != idToHide) {
            filteredTicks << ticks[i];
            filteredValues << values[i];
        }
    } 

    QCPBars *ganttBars = new QCPBars(ui->customPlot->xAxis, ui->customPlot->yAxis); // QCPBars provided by QCustomPlot
    
    // Use the filtered data to set the bars, so the task we want to hide will not be plotted
    ganttBars->setData(filteredTicks, filteredValues); 

    // Bars styling
    ganttBars->setWidth(0.6); 
    ganttBars->setPen(QPen(Qt::black));
    ganttBars->setBrush(QColor(50, 150, 255, 180));

    double max_id = 0;
    for (double val : values) {
        if (val > max_id) max_id = val;
    } // Set the range of the y-axis based on the maximum task ID to ensure all tasks are visible

    // Modify axes ranges to fit the new data
    ui->customPlot->xAxis->setRange(0, ui->spinX->value());
    
    // Axis range is set to a fixed value to avoid issues when hiding tasks
    ui->customPlot->yAxis->setRange(-1.5, 6); 

    ui->customPlot->replot();

    // Status label update with utilization and schedulability information from the simulation result
    ui->statusLabel->setText(QString("U: %1 | Schedulable: %2")
                         .arg(res.utilization_factor()).arg(res.schedulable() ? "YES" : "NO"));
}

// SLOTS (and aux functions) //

/**
 * @brief Triggered when there is data available to read from the TCP socket
 */
void Client::onReadyRead() {
    while (tcpSocket->canReadLine()) { 
        QByteArray line = tcpSocket->readLine().trimmed();
        if (!line.isEmpty()) processJsonLine(line); // Process each line as a separate JSON message
    }
}

/**
 * @brief Triggered when the user clicks the "Begin Simulation" button
*/
void Client::on_btnBeginSimulation_clicked() {
    // Get data from ui to create currentTasks
    if (currentTasks.isEmpty()) {
        QMessageBox::warning(this, "Error", "No tasks to simulate.");
        return;
    }

    int index = ui->comboAlgorithm->currentIndex();
    Algorithm selectedAlg;

    switch (index) {
        case 0:  
            for (const Task &t : currentTasks) { // In Rate Monotonic, check that Deadline equals Period for all tasks
                if (t.deadline() != t.period()) {
                    QMessageBox::critical(this, "Error", 
                        QString("Task ID %1 error: In Rate Monotonic, the Period (%2) and Deadline (%3) must be equal.\n")
                        .arg(t.id())
                        .arg(t.period())
                        .arg(t.deadline()));
                }
            }
            selectedAlg = Algorithm::RateMonotonic; 
            break;
        case 1:  selectedAlg = Algorithm::EarliestDeadlineFirst; break;
        case 2:  selectedAlg = Algorithm::LeastLaxityFirst; break;
        case 3:  selectedAlg = Algorithm::DeadlineMonotonic; break;
        default: selectedAlg = Algorithm::RateMonotonic; break;
    }

    Scheduler scheduler;
    // run the simulation with the selected algorithm and current tasks
    this->lastSimulation = scheduler.run(selectedAlg, currentTasks);

    ShowResultSimulation(this->lastSimulation);

    ui->statusLabel->setText(QString("Simulation completed. Utilization: %1, Schedulable: %2")
                         .arg(this->lastSimulation.utilization_factor()).arg(this->lastSimulation.schedulable() ? "YES" : "NO"));
}

/**
 * @brief It opens a color dialog to let the user select a new color for the bars in the plot
 */
void Client::on_btnChangeColors_clicked() {
    if (ui->customPlot->plottableCount() == 0) return; // If there are no bars plotted, we cannot change colors, so we just return without doing anything

    // Open a color dialog to let the user select a new color for the bars in the plot
    QColor selectedColor = QColorDialog::getColor(Qt::blue, this, "Select Bar Color");

    if (selectedColor.isValid()) {
        QCPBars *bars = qobject_cast<QCPBars*>(ui->customPlot->plottable(0));
        if (bars) {
            // Apply the selected color to the bars, adjusting the alpha for better visualization
            selectedColor.setAlpha(180); 
            bars->setBrush(selectedColor);
            bars->setPen(QPen(selectedColor.darker()));
            ui->customPlot->replot();
        }
    }
}

/**
 * @brief Applies the filter to hide the specified task
 */
void Client::on_spinX_valueChanged(int value) {
    ui->customPlot->xAxis->setRange(0, value > 0 ? value : 10);
    ui->customPlot->replot();
}

/**
 * @brief Converts a QImage to a base64-encoded string, which can be included in JSON messages sent to the server
*/
QString Client::imageToBase64(const QImage &img) {
    if (img.isNull()) return "";
    QByteArray ba;
    QBuffer buffer(&ba);
    buffer.open(QIODevice::WriteOnly); // Save the image to the buffer in PNG format
    img.save(&buffer, "PNG"); // Save the image to the buffer
    return QString::fromLatin1(ba.toBase64());
}

/**
 * @brief Sets a connected status message and request the lists of simulations
 */
void Client::onConnected() {
    ui->statusLabel->setText("Connected to server!");
    ui->connectButton->setEnabled(false);
    requestSimulationsList();
}

/**
 * @brief Sets a disconnected status message and re-enables the connect button to allow the user to attempt to reconnect to the server.
 */
void Client::onDisconnected() {
    ui->statusLabel->setText("Disconnected from server.");
    ui->connectButton->setEnabled(true);
}

/**
 * @brief Creates a new tasks based on the parameters given
 */
void Client::on_btnAddLocalTask_clicked() {
    Task t; 
    // Get task parameters from the UI and create a new Task object
    t.setId(ui->spinTaskId->value());
    t.setPeriod(ui->spinPeriod->value());
    t.setPriority(ui->spinPeriod->value()); // In Rate Monotonic, priority is determined by the period, so we set it equal to the period value
    t.setDeadline(ui->spinDeadline->value());
    t.setCapacity(ui->spinCapacity->value());
    
    currentTasks.append(t); // Add the new task to the local list of tasks
    
    // Show the added task in the local task list widget
    ui->localTaskListWidget->addItem(QString("Task %1: [P=%2, C=%3, D=%4]")
                                        .arg(t.id())
                                        .arg(t.period())
                                        .arg(ui->spinCapacity->value())
                                        .arg(t.deadline()));
    
    ui->spinTaskId->setValue(ui->spinTaskId->value() + 1);

}

/**
 * @brief Clear lists of tasks
 */
void Client::on_btnClearTasks_clicked() {
    currentTasks.clear();
    ui->localTaskListWidget->clear();
    ui->statusLabel->setText("Local tasks cleared.");
}

/**
 * @brief Saves the simulation result to the server
 */
void Client::on_btnSaveSimulation_clicked() {
    // Check connectivity and data before sending the save request to the server
    if (tcpSocket->state() != QAbstractSocket::ConnectedState) {
        QMessageBox::warning(this, "Error", "You must be connected to the server to save.");
        return;
    }

    // Check that there is a simulation result to save by checking if the timeline has data
    if (lastSimulation.getTimelineTicks().isEmpty()) {
        QMessageBox::warning(this, "Error", "No simulation results to save. Run simulation first.");
        return;
    }

    // Get image from the plot
    QPixmap pixmap = ui->customPlot->toPixmap();
    QImage captura = pixmap.toImage();

    const QStringList algorithms = {"RM", "EDF", "LLF", "DM"};
    
    // Create a JSON request to save the simulation, including metadata and the image encoded in base64
    QJsonObject request;
    request["action"] = "save_simulation";
    request["name"] = QString("Sim_%1").arg(ui->comboAlgorithm->currentText()); 
    request["algorithm"] = algorithms.value(ui->comboAlgorithm->currentIndex(), "RM, EDF, LLF, DM");
    request["task_count"] = currentTasks.size();
    request["schedulable"] = lastSimulation.schedulable();
    request["utilization"] = lastSimulation.utilization_factor();
    request["image"] = imageToBase64(captura); 

    sendJsonRequest(request);
    ui->statusLabel->setText("Saving simulation to server...");
}

/**
 * @brief Applies a hide filter to the task selected
 */
void Client::on_spinHideTask_valueChanged(int id) {
    // If there is no simulation data, we cannot apply the filter, so we just return without doing anything
    if (lastSimulation.getTimelineTicks().isEmpty()) return;
    
    // If there is data, we call the drawing function again
    ShowResultSimulation(lastSimulation);
}

/**
 * @brief Clears filter from the simulation list to show all simulations again
 */
void Client::on_btnClearFilters_clicked() {
    // Block signals to prevent multiple applyFilters calls during reset
    ui->checkFilterDate->blockSignals(true);
    ui->filterTaskSpinBox->blockSignals(true);

    ui->checkFilterDate->setChecked(false); 
    ui->filterDateEdit->setEnabled(false);     
    ui->filterTaskSpinBox->setValue(0);        

    ui->checkFilterDate->blockSignals(false);
    ui->filterTaskSpinBox->blockSignals(false);

    // Apply changes to show everything
    applyFilters();
    ui->statusLabel->setText("Filters cleared. Showing all simulations.");
}

/**
 * @brief Sends a request to the server to delete the selected simulation, after confirming the action with the user.
 */
void Client::on_btnDeleteSimulation_clicked() {
    QListWidgetItem *item = ui->simulationListWidget->currentItem();
    if (!item) {
        QMessageBox::information(this, "Select Item", "Please select a simulation to delete.");
        return;
    }

    int realId = item->data(Qt::UserRole).toInt();
    
    // Safety confirmation
    auto reply = QMessageBox::question(this, "Confirm Delete", 
                                     "Are you sure you want to delete this simulation permanently?",
                                     QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        QJsonObject request;
        request["action"] = "delete_simulation";
        request["id"] = realId;
        
        sendJsonRequest(request);
        ui->statusLabel->setText(QString("Requesting deletion of ID: %1...").arg(realId));
    }
}