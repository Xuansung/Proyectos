#ifndef READER_H
#define READER_H

#include <QThread>
#include "buffer.h"

class Reader : public QThread {
    Q_OBJECT

public:
    Reader(Buffer *buf, int count, int id);

protected:
    void run() override;

private:
    Buffer *buffer;
    int readCount;
    int readerId; // ID of the reader
    std::vector<double> vector; // Vector to store random values for calculations
    void mode(int num);
    void standart_desv(int num);
    void summarization(int num);
};

#endif // READER_H
