/********************************************************************************
** Form generated from reading UI file 'client.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CLIENT_H
#define UI_CLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "./client/qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_Client
{
public:
    QVBoxLayout *mainLayout;
    QGroupBox *groupConnection;
    QHBoxLayout *connHLayout;
    QLabel *lIp;
    QComboBox *hostCombo;
    QLabel *lPort;
    QLineEdit *portLineEdit;
    QPushButton *connectButton;
    QSpacerItem *horizontalSpacer;
    QLabel *statusLabel;
    QTabWidget *tabWidget;
    QWidget *tabSim;
    QVBoxLayout *vLayoutSim;
    QGroupBox *groupTasks;
    QHBoxLayout *hLayoutTasks;
    QFormLayout *formTask;
    QLabel *l1;
    QSpinBox *spinTaskId;
    QLabel *l2;
    QSpinBox *spinPeriod;
    QLabel *l3;
    QSpinBox *spinCapacity;
    QLabel *l4;
    QSpinBox *spinDeadline;
    QPushButton *btnAddLocalTask;
    QPushButton *btnClearTasks;
    QListWidget *localTaskListWidget;
    QCustomPlot *customPlot;
    QHBoxLayout *hLayoutControls;
    QComboBox *comboAlgorithm;
    QPushButton *btnBeginSimulation;
    QPushButton *btnChangeColors;
    QPushButton *btnSaveSimulation;
    QFrame *line_v;
    QLabel *l5;
    QSpinBox *spinX;
    QLabel *l6;
    QSpinBox *spinHideTask;
    QWidget *tabHistory;
    QVBoxLayout *vLayoutHistory;
    QGroupBox *groupFilters;
    QHBoxLayout *hLayoutFilters;
    QLabel *l7;
    QDateEdit *filterDateEdit;
    QLabel *l8;
    QSpinBox *filterTaskSpinBox;
    QPushButton *btnRefreshList;
    QListWidget *simulationListWidget;
    QPushButton *selectedSimulationButton;
    QLabel *labelImagenServidor;

    void setupUi(QDialog *Client)
    {
        if (Client->objectName().isEmpty())
            Client->setObjectName(QString::fromUtf8("Client"));
        Client->resize(1100, 950);
        mainLayout = new QVBoxLayout(Client);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        groupConnection = new QGroupBox(Client);
        groupConnection->setObjectName(QString::fromUtf8("groupConnection"));
        connHLayout = new QHBoxLayout(groupConnection);
        connHLayout->setObjectName(QString::fromUtf8("connHLayout"));
        lIp = new QLabel(groupConnection);
        lIp->setObjectName(QString::fromUtf8("lIp"));

        connHLayout->addWidget(lIp);

        hostCombo = new QComboBox(groupConnection);
        hostCombo->setObjectName(QString::fromUtf8("hostCombo"));
        hostCombo->setEditable(true);

        connHLayout->addWidget(hostCombo);

        lPort = new QLabel(groupConnection);
        lPort->setObjectName(QString::fromUtf8("lPort"));

        connHLayout->addWidget(lPort);

        portLineEdit = new QLineEdit(groupConnection);
        portLineEdit->setObjectName(QString::fromUtf8("portLineEdit"));

        connHLayout->addWidget(portLineEdit);

        connectButton = new QPushButton(groupConnection);
        connectButton->setObjectName(QString::fromUtf8("connectButton"));

        connHLayout->addWidget(connectButton);

        horizontalSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        connHLayout->addItem(horizontalSpacer);

        statusLabel = new QLabel(groupConnection);
        statusLabel->setObjectName(QString::fromUtf8("statusLabel"));

        connHLayout->addWidget(statusLabel);


        mainLayout->addWidget(groupConnection);

        tabWidget = new QTabWidget(Client);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabSim = new QWidget();
        tabSim->setObjectName(QString::fromUtf8("tabSim"));
        vLayoutSim = new QVBoxLayout(tabSim);
        vLayoutSim->setObjectName(QString::fromUtf8("vLayoutSim"));
        groupTasks = new QGroupBox(tabSim);
        groupTasks->setObjectName(QString::fromUtf8("groupTasks"));
        hLayoutTasks = new QHBoxLayout(groupTasks);
        hLayoutTasks->setObjectName(QString::fromUtf8("hLayoutTasks"));
        formTask = new QFormLayout();
        formTask->setObjectName(QString::fromUtf8("formTask"));
        l1 = new QLabel(groupTasks);
        l1->setObjectName(QString::fromUtf8("l1"));

        formTask->setWidget(0, QFormLayout::LabelRole, l1);

        spinTaskId = new QSpinBox(groupTasks);
        spinTaskId->setObjectName(QString::fromUtf8("spinTaskId"));
        spinTaskId->setMinimum(1);

        formTask->setWidget(0, QFormLayout::FieldRole, spinTaskId);

        l2 = new QLabel(groupTasks);
        l2->setObjectName(QString::fromUtf8("l2"));

        formTask->setWidget(1, QFormLayout::LabelRole, l2);

        spinPeriod = new QSpinBox(groupTasks);
        spinPeriod->setObjectName(QString::fromUtf8("spinPeriod"));
        spinPeriod->setMinimum(1);
        spinPeriod->setMaximum(9999);

        formTask->setWidget(1, QFormLayout::FieldRole, spinPeriod);

        l3 = new QLabel(groupTasks);
        l3->setObjectName(QString::fromUtf8("l3"));

        formTask->setWidget(2, QFormLayout::LabelRole, l3);

        spinCapacity = new QSpinBox(groupTasks);
        spinCapacity->setObjectName(QString::fromUtf8("spinCapacity"));
        spinCapacity->setMinimum(1);
        spinCapacity->setMaximum(9999);

        formTask->setWidget(2, QFormLayout::FieldRole, spinCapacity);

        l4 = new QLabel(groupTasks);
        l4->setObjectName(QString::fromUtf8("l4"));

        formTask->setWidget(3, QFormLayout::LabelRole, l4);

        spinDeadline = new QSpinBox(groupTasks);
        spinDeadline->setObjectName(QString::fromUtf8("spinDeadline"));
        spinDeadline->setMinimum(1);
        spinDeadline->setMaximum(9999);

        formTask->setWidget(3, QFormLayout::FieldRole, spinDeadline);

        btnAddLocalTask = new QPushButton(groupTasks);
        btnAddLocalTask->setObjectName(QString::fromUtf8("btnAddLocalTask"));

        formTask->setWidget(4, QFormLayout::SpanningRole, btnAddLocalTask);

        btnClearTasks = new QPushButton(groupTasks);
        btnClearTasks->setObjectName(QString::fromUtf8("btnClearTasks"));

        formTask->setWidget(5, QFormLayout::SpanningRole, btnClearTasks);


        hLayoutTasks->addLayout(formTask);

        localTaskListWidget = new QListWidget(groupTasks);
        localTaskListWidget->setObjectName(QString::fromUtf8("localTaskListWidget"));

        hLayoutTasks->addWidget(localTaskListWidget);


        vLayoutSim->addWidget(groupTasks);

        customPlot = new QCustomPlot(tabSim);
        customPlot->setObjectName(QString::fromUtf8("customPlot"));
        customPlot->setMinimumSize(QSize(0, 350));

        vLayoutSim->addWidget(customPlot);

        hLayoutControls = new QHBoxLayout();
        hLayoutControls->setObjectName(QString::fromUtf8("hLayoutControls"));
        comboAlgorithm = new QComboBox(tabSim);
        comboAlgorithm->addItem(QString());
        comboAlgorithm->addItem(QString());
        comboAlgorithm->addItem(QString());
        comboAlgorithm->addItem(QString());
        comboAlgorithm->setObjectName(QString::fromUtf8("comboAlgorithm"));

        hLayoutControls->addWidget(comboAlgorithm);

        btnBeginSimulation = new QPushButton(tabSim);
        btnBeginSimulation->setObjectName(QString::fromUtf8("btnBeginSimulation"));

        hLayoutControls->addWidget(btnBeginSimulation);

        btnChangeColors = new QPushButton(tabSim);
        btnChangeColors->setObjectName(QString::fromUtf8("btnChangeColors"));

        hLayoutControls->addWidget(btnChangeColors);

        btnSaveSimulation = new QPushButton(tabSim);
        btnSaveSimulation->setObjectName(QString::fromUtf8("btnSaveSimulation"));

        hLayoutControls->addWidget(btnSaveSimulation);

        line_v = new QFrame(tabSim);
        line_v->setObjectName(QString::fromUtf8("line_v"));
        line_v->setFrameShape(QFrame::VLine);
        line_v->setFrameShadow(QFrame::Sunken);

        hLayoutControls->addWidget(line_v);

        l5 = new QLabel(tabSim);
        l5->setObjectName(QString::fromUtf8("l5"));

        hLayoutControls->addWidget(l5);

        spinX = new QSpinBox(tabSim);
        spinX->setObjectName(QString::fromUtf8("spinX"));
        spinX->setMaximum(9999);
        spinX->setValue(100);

        hLayoutControls->addWidget(spinX);

        l6 = new QLabel(tabSim);
        l6->setObjectName(QString::fromUtf8("l6"));

        hLayoutControls->addWidget(l6);

        spinHideTask = new QSpinBox(tabSim);
        spinHideTask->setObjectName(QString::fromUtf8("spinHideTask"));
        spinHideTask->setMinimum(-1);
        spinHideTask->setValue(-1);

        hLayoutControls->addWidget(spinHideTask);


        vLayoutSim->addLayout(hLayoutControls);

        tabWidget->addTab(tabSim, QString());
        tabHistory = new QWidget();
        tabHistory->setObjectName(QString::fromUtf8("tabHistory"));
        vLayoutHistory = new QVBoxLayout(tabHistory);
        vLayoutHistory->setObjectName(QString::fromUtf8("vLayoutHistory"));
        groupFilters = new QGroupBox(tabHistory);
        groupFilters->setObjectName(QString::fromUtf8("groupFilters"));
        hLayoutFilters = new QHBoxLayout(groupFilters);
        hLayoutFilters->setObjectName(QString::fromUtf8("hLayoutFilters"));
        l7 = new QLabel(groupFilters);
        l7->setObjectName(QString::fromUtf8("l7"));

        hLayoutFilters->addWidget(l7);

        filterDateEdit = new QDateEdit(groupFilters);
        filterDateEdit->setObjectName(QString::fromUtf8("filterDateEdit"));
        filterDateEdit->setCalendarPopup(true);

        hLayoutFilters->addWidget(filterDateEdit);

        l8 = new QLabel(groupFilters);
        l8->setObjectName(QString::fromUtf8("l8"));

        hLayoutFilters->addWidget(l8);

        filterTaskSpinBox = new QSpinBox(groupFilters);
        filterTaskSpinBox->setObjectName(QString::fromUtf8("filterTaskSpinBox"));

        hLayoutFilters->addWidget(filterTaskSpinBox);

        btnRefreshList = new QPushButton(groupFilters);
        btnRefreshList->setObjectName(QString::fromUtf8("btnRefreshList"));

        hLayoutFilters->addWidget(btnRefreshList);


        vLayoutHistory->addWidget(groupFilters);

        simulationListWidget = new QListWidget(tabHistory);
        simulationListWidget->setObjectName(QString::fromUtf8("simulationListWidget"));

        vLayoutHistory->addWidget(simulationListWidget);

        selectedSimulationButton = new QPushButton(tabHistory);
        selectedSimulationButton->setObjectName(QString::fromUtf8("selectedSimulationButton"));

        vLayoutHistory->addWidget(selectedSimulationButton);

        labelImagenServidor = new QLabel(tabHistory);
        labelImagenServidor->setObjectName(QString::fromUtf8("labelImagenServidor"));
        labelImagenServidor->setMinimumSize(QSize(0, 300));
        labelImagenServidor->setAlignment(Qt::AlignCenter);

        vLayoutHistory->addWidget(labelImagenServidor);

        tabWidget->addTab(tabHistory, QString());

        mainLayout->addWidget(tabWidget);


        retranslateUi(Client);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Client);
    } // setupUi

    void retranslateUi(QDialog *Client)
    {
        Client->setWindowTitle(QCoreApplication::translate("Client", "Real-Time Scheduler Simulator", nullptr));
        groupConnection->setTitle(QCoreApplication::translate("Client", "Server Connection", nullptr));
        lIp->setText(QCoreApplication::translate("Client", "IP:", nullptr));
        lPort->setText(QCoreApplication::translate("Client", "Port:", nullptr));
        portLineEdit->setText(QCoreApplication::translate("Client", "4242", nullptr));
        connectButton->setText(QCoreApplication::translate("Client", "Connect", nullptr));
        statusLabel->setText(QCoreApplication::translate("Client", "Status: Disconnected", nullptr));
        groupTasks->setTitle(QCoreApplication::translate("Client", "Task Configuration", nullptr));
        l1->setText(QCoreApplication::translate("Client", "ID:", nullptr));
        l2->setText(QCoreApplication::translate("Client", "Period (T):", nullptr));
        l3->setText(QCoreApplication::translate("Client", "Capacity (C):", nullptr));
        l4->setText(QCoreApplication::translate("Client", "Deadline (D):", nullptr));
        btnAddLocalTask->setText(QCoreApplication::translate("Client", "Add Task", nullptr));
        btnClearTasks->setText(QCoreApplication::translate("Client", "Clear All Tasks", nullptr));
        comboAlgorithm->setItemText(0, QCoreApplication::translate("Client", "Rate Monotonic", nullptr));
        comboAlgorithm->setItemText(1, QCoreApplication::translate("Client", "Earliest Deadline First", nullptr));
        comboAlgorithm->setItemText(2, QCoreApplication::translate("Client", "Least Laxity First", nullptr));
        comboAlgorithm->setItemText(3, QCoreApplication::translate("Client", "Deadline Monotonic", nullptr));

        btnBeginSimulation->setText(QCoreApplication::translate("Client", "RUN", nullptr));
        btnChangeColors->setText(QString());
#if QT_CONFIG(tooltip)
        btnChangeColors->setToolTip(QCoreApplication::translate("Client", "Change plot color", nullptr));
#endif // QT_CONFIG(tooltip)
        btnSaveSimulation->setText(QCoreApplication::translate("Client", "SAVE TO SERVER", nullptr));
        l5->setText(QCoreApplication::translate("Client", "X-Range:", nullptr));
        l6->setText(QCoreApplication::translate("Client", "Hide ID:", nullptr));
        spinHideTask->setSpecialValueText(QCoreApplication::translate("Client", "None", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabSim), QCoreApplication::translate("Client", "Simulation Builder", nullptr));
        groupFilters->setTitle(QCoreApplication::translate("Client", "Filters", nullptr));
        l7->setText(QCoreApplication::translate("Client", "Date:", nullptr));
        l8->setText(QCoreApplication::translate("Client", "Min Tasks:", nullptr));
        btnRefreshList->setText(QCoreApplication::translate("Client", "Refresh List", nullptr));
        selectedSimulationButton->setText(QCoreApplication::translate("Client", "Download & View Image", nullptr));
        labelImagenServidor->setText(QCoreApplication::translate("Client", "No image loaded", nullptr));
        labelImagenServidor->setStyleSheet(QCoreApplication::translate("Client", "border: 2px dashed #ccc; background: #eee;", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabHistory), QCoreApplication::translate("Client", "Simulation History", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Client: public Ui_Client {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CLIENT_H
