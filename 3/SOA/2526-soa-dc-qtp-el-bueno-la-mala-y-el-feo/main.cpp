#include <QCoreApplication>
#include <QCommandLineParser>
#include <QElapsedTimer>
#include <QThreadPool>
#include <QDebug>
#include <sched.h>
#include <pthread.h>
#include <cstdlib>
#include <ctime>

#include "statisticstask.h"

// Forward declaration of the Divide & Conquer solution function
void dNCSolution(const int begin, const int end, const int n, std::vector<int>& vec);
// Sets the real-time scheduling policy for the calling thread. Must be run as root to take effect.
void setRealtimeScheduling(int policy) {
    sched_param param;
    param.sched_priority = sched_get_priority_max(policy);
    int result = pthread_setschedparam(pthread_self(), policy, &param);
    if (result != 0) {
        qWarning() << "Warning: Could not set real-time scheduling. "
                      "Try running as root. Error code:" << result;
    } else {
        QString policyName = (policy == SCHED_RR) ? "Round Robin (SCHED_RR)" : "FIFO (SCHED_FIFO)";
        qDebug() << "Scheduling policy set to:" << policyName;
    }
}

int main(int argc, char *argv[]) {
    QCoreApplication a(argc, argv);
    QCommandLineParser parser;
    // Set up command-line options
    parser.setApplicationDescription("Calculates mode, std deviation and summation over a 100-element vector.\n"
                                   "Usage:\n"
                                   "  -d VALOR  Divide & Conquer (0 = 1 thread, 1 = 2 sub-lists, 2 = 4, ...)\n"
                                   "  -p VALOR  QThreadPool (VALOR = number of threads)\n"
                                   "  -rr       Real-time Round Robin scheduling\n"
                                   "  -rf       Real-time FIFO scheduling");
    parser.addHelpOption();
    parser.addOption(QCommandLineOption("d", "Divide & Conquer strategy. VALOR = depth of division (0 = 1 thread).", "VALOR"));
    parser.addOption(QCommandLineOption("p", "QThreadPool strategy. VALOR = number of threads in the pool.", "VALOR"));
    parser.addOption(QCommandLineOption("rr", "Real-time Round Robin scheduling."));
    parser.addOption(QCommandLineOption("rf", "Real-time FIFO scheduling."));
    parser.process(a);
    // Validate mutually exclusive options
    if (parser.isSet("d") && parser.isSet("p")) {
        qCritical() << "Error: -d and -p are mutually exclusive.";
        parser.showHelp(1);
    }
    if (parser.isSet("rr") && parser.isSet("rf")) {
        qCritical() << "Error: -rr and -rf are mutually exclusive.";
        parser.showHelp(1);
    }
    // Generate the 100-element vector with random values
    srand(time(nullptr)); // Seed the random number generator
    const int elements = 100; // Size of the vector
    std::vector<int> data(elements);
    for(int i = 0; i < elements; i++) 
        data[i] = std::rand() % 100000000;
    // Apply scheduling policy if requested
    if (parser.isSet("rr")) {
        setRealtimeScheduling(SCHED_RR);
    } else if (parser.isSet("rf")) {
       setRealtimeScheduling(SCHED_FIFO);
    }
    // Prepare timer
    const int executionCount = 5; // Number of times to execute the calculations
    qint64 mintime = -1; // Total execution time in milliseconds 
    // Divide & Conquer strategy
    if (parser.isSet("d")) {
        int n = parser.value("d").toInt();
        qDebug() << "Running Divide & Conquer with depth:" << n << " (Number of threads: " << (1 << n) << ")";
        for (int i = 0; i < executionCount; i++) {
            std::vector<int> dataCopy = data; // Create a copy of the original data because summation() modifies the vector.
            QElapsedTimer timer;
            timer.start();
            dNCSolution(0, elements, n, dataCopy);
            qint64 elapsedtime = timer.nsecsElapsed(); // in nanoseconds
            if (mintime == -1 || elapsedtime < mintime) {
                mintime = elapsedtime; // Update minimum time if this execution is faster
            }
        }
        qDebug() << "Minimum execution time for Divide & Conquer with depth " << n << ": " << mintime/1000000 << " ms and " << mintime%1000000 << " ns";
    } else if (parser.isSet("p")) { // QthreadPool strategy
        int n = parser.value("p").toInt(); // size of the threadpool
        qDebug() << "Running QThreadPool with a pool of size:" << n;
        QThreadPool::globalInstance()->setMaxThreadCount(n);
    
        for (int i = 0; i < executionCount; i++) {
            std::vector<int> dataCopy = data;
            QElapsedTimer timer;
            timer.start();
            for (int idx = 0; idx < elements; idx++) {
                StatisticsTask *task = new StatisticsTask(idx, dataCopy);
                QThreadPool::globalInstance()->start(task);
            }
            QThreadPool::globalInstance()->waitForDone(); // Wait for them to finish
            qint64 elapsedtime = timer.nsecsElapsed();
            if (mintime == -1 || elapsedtime < mintime) {
                mintime = elapsedtime; // Update minimum time if this execution is faster
            }
        }
        qDebug() << "Minimum execution time for QThreadPool with pool size " << n << ": " << mintime/1000000 << " ms and " << mintime%1000000 << " ns";
    } else {
        qDebug() << "You must specify the strategy to be used (-d or -p). Use --help for more information.";
    }
    

    return 0;
}
