#include "bbdd.h"

// Convert algorithm enum to string for database storage
inline QString algoToString(const Algorithm &algorithm) {
    switch (algorithm) {
        case Algorithm::RateMonotonic:         return "RM";
        case Algorithm::EarliestDeadlineFirst: return "EDF";
        case Algorithm::LeastLaxityFirst:      return "LLF";
        case Algorithm::DeadlineMonotonic:     return "DM";
    }
    return "RM";
}


// Convert string back to algorithm enum
inline Algorithm stringToAlgo(const QString &s) {
    if (s == "EDF") return Algorithm::EarliestDeadlineFirst;
    if (s == "LLF") return Algorithm::LeastLaxityFirst;
    if (s == "DM")  return Algorithm::DeadlineMonotonic;
    return Algorithm::RateMonotonic;
}


// Serialize image into binary blob
static QByteArray imageToBlob(const QImage &image) {
    QByteArray blob;
    QBuffer buffer(&blob);
    buffer.open(QIODevice::WriteOnly);
    if (!image.isNull())
        image.save(&buffer, "PNG");
    return blob;
}


// Convert list of objects to binary blob
template<typename T>
static QByteArray listToBlob(const QList<T> &list) {
    QByteArray blob;
    QDataStream s(&blob, QIODevice::WriteOnly);
    s << list;
    return blob;
}


// Convert binary blob back to list of objects
template<typename T>
static QList<T> blobToList(const QByteArray &blob) {
    QList<T> list;
    if(blob.isEmpty())
        return list;
    QDataStream s(blob);
    s >> list;
    return list;
}


// Constructor
BBDD::BBDD() {}


// Open SQLite database connection
bool BBDD::initDatabase(const QString &nameFile) {
    database_ = QSqlDatabase::addDatabase("QSQLITE");
    database_.setDatabaseName(nameFile);
    if (!database_.open()) {
        error_ = database_.lastError().text();
        return false;
    }

    // Enable foreign keys
    QSqlQuery(database_).exec("PRAGMA foreign_keys = ON");
    return true;
}


// Create database tables if they do not exist
bool BBDD::confDatabase() {
    QSqlQuery query(database_);

    // Create main index table
    if (!query.exec(DB::CREATE_INDEX)) {
        error_ = database_.lastError().text();
        return false;
    }

    // Create data table (images, timeline, tasks)
    if (!query.exec(DB::CREATE_DATA)) {
        error_ = database_.lastError().text();
        return false;
    }
    return true;
}


// Insert simulation and related data in transactional way
bool BBDD::insertSimulation(const Simulation &simulation, const QList<Task> &tasks, const QDate &date, const QTime &time, int &id) {
    // Start transaction to ensure consistency
    if (!database_.transaction()) {
        error_ = database_.lastError().text();
        return false;
    }

    QSqlQuery query(database_);

    // Insert main simulation metadata
    query.prepare("INSERT INTO " + DB::T_INDEX + " ("
                  + DB::C_NAME + "," + DB::C_DATE + "," + DB::C_TIME + ","
                  + DB::C_ALGO + "," + DB::C_NTASKS + "," + DB::C_SCHED + ","
                  + DB::C_UTIL + ") VALUES (?,?,?,?,?,?,?)");
        query.addBindValue(simulation.name());
        query.addBindValue(date.toString(Qt::ISODate));
        query.addBindValue(time.toString("HH:mm:ss"));
        query.addBindValue(algoToString(simulation.algorithm()));
        query.addBindValue(tasks.size());
        query.addBindValue(simulation.schedulable());
        query.addBindValue(simulation.utilization_factor());

        if (!query.exec()) {
            error_ = query.lastError().text();
            database_.rollback();
            return false;
        }

        // Get generated ID
        id = query.lastInsertId().toInt();

        // Insert binary data (image, timeline, tasks)
        QSqlQuery q2(database_);
        q2.prepare("INSERT INTO " + DB::T_DATA + " ("
                   + DB::C_SIM_ID + "," + DB::C_IMAGE + ","
                   + DB::C_TIMELN + "," + DB::C_TASKS + ") VALUES (?,?,?,?)");

        q2.addBindValue(id);
        q2.addBindValue(imageToBlob(simulation.image()));
        q2.addBindValue(listToBlob(simulation.timeline()));
        q2.addBindValue(listToBlob(tasks));

        if (!q2.exec()) {
            error_ = q2.lastError().text();
            database_.rollback();
            return false;
        }

        // Commit transaction
        return database_.commit();
}


// Delete simulation by id
bool BBDD::deleteSimulation(int id) {
    QSqlQuery query(database_);

    query.prepare("DELETE FROM " + DB::T_INDEX + " WHERE " + DB::C_ID + "=?");
    query.addBindValue(id);

    if(!query.exec()) {
        error_ = query.lastError().text();
        return false;
    }

    // Check if something was actually deleted
    if (query.numRowsAffected() == 0) {
        error_ = "No existe una simulación con ese id.";
        return false;
    }
    return true;
}


// Load a full simulation (metada and data)
bool BBDD::loadSimulation(int id, Simulation &simulation, QList<Task> &tasks) {
    QSqlQuery query(database_);

    // Join index and data tables
    query.prepare("SELECT i." + DB::C_NAME + ", i." + DB::C_ALGO + ", i." + DB::C_SCHED + ", i." + DB::C_UTIL + ", d." + DB::C_TIMELN + ", d." + DB::C_TASKS + ", d."+ DB::C_IMAGE
                   + " FROM " + DB::T_INDEX + " i JOIN " + DB::T_DATA + " d ON i."
                   + DB::C_ID + " = d." + DB::C_SIM_ID
                   + " WHERE i." + DB::C_ID + " =?" );

    query.addBindValue(id);

    if(!query.exec()) {
        error_ = query.lastError().text();
        return false;
    }

    if(!query.next()) {
        error_ = "Simulation did not found.";
        return false;
    }

    // Fill simulation object
    simulation.setName(query.value(0).toString());
    simulation.setAlgorithm(stringToAlgo(query.value(1).toString()));
    simulation.setSchedulable(query.value(2).toBool());
    simulation.setUtilization(query.value(3).toDouble());
    simulation.setTimeline(blobToList<Step>(query.value(4).toByteArray()));
    tasks = blobToList<Task>(query.value(5).toByteArray());

    // Load image from blob
    QImage image;
    image.loadFromData(query.value(6).toByteArray(), "PNG");
    simulation.setImage(image);

    return true;
}


// Get all simulations ordered by date
QList<Simulation> BBDD::getSimulationList() {
    QList<Simulation> list;
    QSqlQuery query(database_);

    query.exec("SELECT " + DB::C_ID + "," + DB::C_NAME + "," + DB::C_DATE + ","
           + DB::C_TIME + "," + DB::C_NTASKS + "," + DB::C_ALGO + " FROM "
           + DB::T_INDEX + " ORDER BY " + DB::C_DATE + " DESC");

    while(query.next()) {
        Simulation simulation;
        simulation.setId(query.value(0).toInt());
        simulation.setName(query.value(1).toString());
        simulation.setDate(QDate::fromString(query.value(2).toString(), Qt::ISODate));
        simulation.setTime(QTime::fromString(query.value(3).toString(), "HH:mm:ss"));
        simulation.setNTask(query.value(4).toInt());
        simulation.setAlgorithm(stringToAlgo(query.value(5).toString()));
        list.append(simulation);
    }
    return list;
}


// Get filtered simulations based on parameters
QList<Simulation> BBDD::getFilteredList(const QDate &start, const QDate &fin,int minTasks, int maxTasks, const QString &algorithm) {
    QList<Simulation> list;

    QString sql = "SELECT " + DB::C_ID + "," + DB::C_NAME + "," + DB::C_DATE + ","
                  + DB::C_TIME + "," + DB::C_NTASKS + "," + DB::C_ALGO + " FROM "
                  + DB::T_INDEX + " WHERE "
                  + DB::C_DATE + " BETWEEN ? AND ? AND "
                  + DB::C_NTASKS + " BETWEEN ? AND ?";

    if (!algorithm.isEmpty())
        sql += " AND " + DB::C_ALGO + " = ?";

    QSqlQuery query(database_);
    query.prepare(sql);

    query.addBindValue(start.toString(Qt::ISODate));
    query.addBindValue(fin.toString(Qt::ISODate));
    query.addBindValue(minTasks);
    query.addBindValue(maxTasks);

    if (!algorithm.isEmpty()) query.addBindValue(algorithm);

    if (!query.exec()) {
        error_ = query.lastError().text();
        return list;
    }

    while (query.next()) {
        Simulation simulation;
        simulation.setId(query.value(0).toInt());
        simulation.setName(query.value(1).toString());
        simulation.setDate(QDate::fromString(query.value(2).toString(), Qt::ISODate));
        simulation.setTime(QTime::fromString(query.value(3).toString(), "HH:mm:ss"));
        simulation.setNTask(query.value(4).toInt());
        simulation.setAlgorithm(stringToAlgo(query.value(5).toString()));
        list.append(simulation);
    }
    return list;
}
