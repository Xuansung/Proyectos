#include "writer.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QThread>

void Writer::run() {
    for (int i = 0; i < writeCount; ++i) {
        int num = QRandomGenerator::global()->bounded(100);
        int rear = buffer->write(num);
        // Check if the write was successful. 
        if (rear == -1) {
            qDebug() << "Limit of the writer exceed. Writer" << writerId << "prematurely ended.";
            break; // Exit for bucle.
        }

        qDebug() <<  i << "Writer(" << QThread::currentThreadId() << ") ID:" << writerId << "Writing from pos:" << rear << ", Value:" << num;
        QThread::msleep(QRandomGenerator::global()->bounded(266)); // Simulate time to produce item
    }
    qDebug() << "-----writing finished write" << writerId << "-----";

}
