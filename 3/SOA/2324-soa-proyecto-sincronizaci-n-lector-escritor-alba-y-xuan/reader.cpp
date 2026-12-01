#include "reader.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QThread>

Reader::Reader(Buffer *buf, int count, int id) : buffer(buf), readCount(count), readerId(id) {
    vector.resize(100);
    for(int i = 0; i < 100; i++) {
        vector[i] = QRandomGenerator::global()->bounded(100);
    }
}

void Reader::run() {
    for (int i = 0; i < readCount; i++) {

        std::pair<int, int> result = buffer->read(readerId);
        int num = result.first; // Number readed
        int front = result.second; // Position of the front
        qDebug() << i << "Reader(" << QThread::currentThreadId() << ") ID:" << readerId << "Reading from pos:" << front << ", Value:" << num;
        
        switch (readerId) {
            case 1:
                mode(num);
                break;
            case 2:
                standart_desv(num);
                break;
            case 3:
                summarization(num);
                break;
            default:                
                break;

        }
        QThread::msleep(QRandomGenerator::global()->bounded(200)); // Simulate time to process item
    }
    qDebug() << "-----Reader finished read " << readerId << "-----";
}

void Reader::mode(int num) {
    std::map<double,int> frequency;

    for (int i = 0; i < 100; i++) {
        vector[i] -= num;
        frequency[vector[i]]++;
    }
    std::vector<std::pair<double, int>> freqVec(frequency.begin(), frequency.end());
    std::sort(freqVec.begin(), freqVec.end(), [](const std::pair<double, int>& a, const std::pair<double, int>& b) {
        return a.second > b.second; // Sort by frequency
    });
    QString top3 = "";
    for( int i = 0; i < std::min(3, static_cast<int>(freqVec.size())); i++) {
        top3 += QString("Value: %1, Frequency: %2 \n").arg(freqVec[i].first).arg(freqVec[i].second);
    }
    qDebug().noquote() << "Top 3 most frequent values for Reader " << readerId << ": " << top3;
}

void Reader::standart_desv(int num) {
    for (int i = 0; i < 100; i++) {
        vector[i] = (vector[i] + num) / 2.0; 
    }
    double sum = 0;
    for (int i = 0; i < 100; i++) {
        sum += vector[i];
    }
    double mean = sum / 100.0;

    double variance = 0;
    for (int i = 0; i < 100; i++) {
        variance += std::pow(vector[i] - mean, 2);
    }
    double standartdesv = std::sqrt(variance/ 100.0);
    qDebug() << "Reader " << readerId << ", Standard Deviation: " << standartdesv;
}

void Reader::summarization(int num) {
    double summation = 0;
    for (int i = 0; i < 100; i++) {
        summation += vector[i] * num;
    }
    double result = summation * num;
    qDebug() << "Reader " << readerId << " Summarization: " << result;
}
