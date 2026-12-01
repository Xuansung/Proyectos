#ifndef STATISTICSTASK_H
#define STATISTICSTASK_H

#include <QRunnable>
#include <vector>

// Class that defines the task each thread from the pool is going to run
class StatisticsTask : public QRunnable
{
public:
    StatisticsTask(const int idx, const std::vector<int>& vec) : index{idx}, vector{vec} {};
    void run() override;

private:
    int index;
    std::vector<int> vector;
};

#endif // STATISTICSTASK_H

