#ifndef BBDD_H
#define BBDD_H

#include <QObject>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlTableModel>
#include <QString>
#include <QDate>
#include <QList>
#include <QBuffer>
#include "core/task.h"

namespace DB {
    // Table names
    const QString T_INDEX = "simulation_index";
    const QString T_DATA  = "simulation_data";

    // Column names
    const QString C_ID = "id", C_NAME = "name", C_DATE = "date", C_TIME = "time";
    const QString C_ALGO = "algorithm", C_NTASKS = "num_tasks";
    const QString C_SCHED = "schedulable", C_UTIL = "utilization_factor";
    const QString C_SIM_ID = "simulation_id", C_IMAGE = "image_blob";
    const QString C_TIMELN = "timeline_blob", C_TASKS = "tasks_blob";

    // Create main index table
    const QString CREATE_INDEX =
        "CREATE TABLE IF NOT EXISTS " + T_INDEX + " ("
        + C_ID     + " INTEGER PRIMARY KEY AUTOINCREMENT,"
        + C_NAME   + " TEXT NOT NULL,"
        + C_DATE   + " TEXT NOT NULL,"
        + C_TIME   + " TEXT NOT NULL,"
        + C_ALGO   + " TEXT NOT NULL,"
        + C_NTASKS + " INTEGER NOT NULL,"
        + C_SCHED  + " INTEGER NOT NULL,"
        + C_UTIL   + " REAL    NOT NULL)";

    // Create data table (binary data)
    const QString CREATE_DATA =
        "CREATE TABLE IF NOT EXISTS " + T_DATA + " ("
        + C_SIM_ID + " INTEGER PRIMARY KEY,"
        + C_IMAGE  + " BLOB,"
        + C_TIMELN + " BLOB,"
        + C_TASKS  + " BLOB,"
        "FOREIGN KEY(" + C_SIM_ID + ") REFERENCES "
        + T_INDEX + "(" + C_ID + ") ON DELETE CASCADE)";
}


// Database handler class. Manages connection, insertion, loading and deletion
// of simulations using an SQLite database
class BBDD
{
 public:
    BBDD();
    ~BBDD() {close();}

    // Initialize database connection
    bool initDatabase(const QString &nameFile);

    // Create required tables
    bool confDatabase();

    // Close database connection
    void close() {if (database_.isOpen()) database_.close();}

    // Return last error
    QString getError() const { return error_;}

    // Insert a simulation and its data
    bool insertSimulation(const Simulation &simulation, const QList<Task> &tasks, const QDate &date, const QTime &time, int &id);

    // Load a simulation by id
    bool loadSimulation(int id, Simulation &simulation, QList<Task> &tasks);

    // Delete simulation by id
    bool deleteSimulation(int id);

    // Get all simulations
    QList<Simulation> getSimulationList();

    // Get filtered simulations
    QList<Simulation> getFilteredList(const QDate &start, const QDate &fin, int minTasks, int maxTasks, const QString &algorithm);

 private:
    QSqlDatabase database_; // SQLite connections
    QString error_;         // Last error message
};

#endif // BBDD_H
