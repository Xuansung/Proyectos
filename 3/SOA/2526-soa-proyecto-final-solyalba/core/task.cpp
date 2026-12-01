#include "task.h"
#include <algorithm>
#include <cmath>
#include <QMap>


Simulation Scheduler::RM(QList<Task> tasks) {
    Simulation sim;

    // Sort tasks by priority (shorter period means high priority)
    std::sort(tasks.begin(), tasks.end());

    QList<Step> timeline;
    // Simple simulation horizon
    const int maxTime = 100;
    // Remaining execution time per task
    QMap<int, int> remainingCapacity;

    // Initialize remaining capacity
    for (const Task& task : tasks) {
        remainingCapacity[task.id()] = 0;
    }

    for(int time = 0; time < maxTime; time++) {
        // Pick the first task that is released at this time as they are already sorted by priority
        for (const Task& task: tasks) {
            if (time % task.period() == 0) 
                remainingCapacity[task.id()] = task.capacity();
        }

        int selectedId = -1;
        for (const Task& task: tasks) {
            if (remainingCapacity[task.id()] > 0) {
                selectedId = task.id();
                break; // pick the highest priority ready task
            }
        }
        Step step;
        step.unit_time_ = time;
        step.task_ = selectedId;
        timeline.push_back(step);

        if (selectedId != -1) 
            remainingCapacity[selectedId]--;
    }

    // Compute utilization factor
    double utilization = 0.0;
    for (const Task& task : tasks) {
        if (task.period() > 0)
            utilization += (double)task.capacity() / task.period();
    }

    // RM schedulability test
    int n = tasks.size();
    double bound = n * (pow(2.0, 1.0 / n) - 1);
    bool schedulable = utilization <= bound;

    // Fill simulation result
    sim.setName("Rate Monotonic");
    sim.setAlgorithm(Algorithm::RateMonotonic);
    sim.setTimeline(timeline);
    sim.setUtilization(utilization);
    sim.setSchedulable(schedulable);

    return sim;
}


Simulation Scheduler::EDF(QList<Task> tasks) {
    Simulation sim;

    QList<Step> timeline;
    const int maxTime = 100;
    // Remaining execution time for each task
    QMap<int, int> remainingCapacity;
    QMap<int, int> absoluteDeadline;

    // Initialize remaining capacity with task capacities
    for (const Task& task : tasks) {
        remainingCapacity[task.id()] = 0;
        absoluteDeadline[task.id()] = 0; // initial deadline at first release
    }

    for(int time = 0; time < maxTime; time++) {
        // Pick task with closest deadline
        for (const Task& task : tasks) {
            // Check if task is released at this time
            if (time % task.period() == 0) {
                remainingCapacity[task.id()] = task.capacity();
                absoluteDeadline[task.id()] = time + task.deadline();
            }
        }
        int selectedId = -1;
        int earliestDeadline = INT_MAX;
        for (const Task& task : tasks) {
            if (remainingCapacity[task.id()] > 0 && absoluteDeadline[task.id()] < earliestDeadline) {
                earliestDeadline = absoluteDeadline[task.id()];
                selectedId = task.id();
            }
        }
        Step step;
        step.unit_time_ = time;
        step.task_ = selectedId;
        timeline.push_back(step);
        if (selectedId != -1) 
            remainingCapacity[selectedId]--;
    }

    // Compute CPU utilization factor
    double utilization = 0.0;
    for (const Task& task : tasks) {
        if (task.period() > 0)
            utilization += (double)task.capacity() / task.period();
    }

    // EDF schedulability test
    bool schedulable = utilization <= 1.0;

    sim.setName("Earliest Deadline First");
    sim.setAlgorithm(Algorithm::EarliestDeadlineFirst);
    sim.setTimeline(timeline);
    sim.setUtilization(utilization);
    sim.setSchedulable(schedulable);

    return sim;
}


Simulation Scheduler::LLF(QList<Task> tasks) {
    Simulation sim;

    QList<Step> timeline;
    const int maxTime = 100;
    // Remaining execution time for each task
    QMap<int, int> remainingCapacity;
    QMap<int, int> absoluteDeadline;

    // Initialize remaining capacity with task capacities
    for (const Task& task : tasks) {
        remainingCapacity[task.id()] = 0;
        absoluteDeadline[task.id()] = 0; // initial deadline at first release
    }

    for(int time = 0; time < maxTime; time++) {
        // Pick task with closest deadline
        for (const Task& task : tasks) {
            // Check if task is released at this time
            if (time % task.period() == 0) {
                remainingCapacity[task.id()] = task.capacity();
                absoluteDeadline[task.id()] = time + task.deadline();
            }
        }
        int selectedId = -1;
        int minLaxity = INT_MAX;
        for (const Task& task : tasks) {
            if (remainingCapacity[task.id()] > 0) {
                int laxity = absoluteDeadline[task.id()] - time - remainingCapacity[task.id()];
                if (laxity < minLaxity) {
                    minLaxity = laxity;
                    selectedId = task.id();
                }
            }
        }
        Step step;
        step.unit_time_ = time;
        step.task_ = selectedId;
        timeline.push_back(step);
        if (selectedId != -1) 
            remainingCapacity[selectedId]--;
    }

    // Compute CPU utilization factor
    double utilization = 0.0;
    for (const Task& task : tasks) {
        if (task.period() > 0)
            utilization += (double)task.capacity() / task.period();
    }

    // Fill simulation result
    sim.setName("Least Laxity First");
    sim.setAlgorithm(Algorithm::LeastLaxityFirst);
    sim.setTimeline(timeline);
    sim.setUtilization(utilization);

    // LLF is dynamic, so schedulability is approximated using utilization bound
    sim.setSchedulable(utilization <= 1.0);

    return sim;
}


Simulation Scheduler::DM(QList<Task> tasks){
     Simulation sim;

    // Sort tasks by priority (shorter period means high priority)
    std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
        return a.deadline() < b.deadline(); // Sort by deadline for DM
    });

    QList<Step> timeline;
    // Simple simulation horizon
    const int maxTime = 100;
    // Remaining execution time per task
    QMap<int, int> remainingCapacity;

    // Initialize remaining capacity
    for (const Task& task : tasks) {
        remainingCapacity[task.id()] = 0;
    }

    for(int time = 0; time < maxTime; time++) {
        // Pick the first task that is released at this time as they are already sorted by priority
        for (const Task& task: tasks) {
            if (time % task.period() == 0) 
                remainingCapacity[task.id()] = task.capacity();
        }

        int selectedId = -1;
        for (const Task& task: tasks) {
            if (remainingCapacity[task.id()] > 0) {
                selectedId = task.id();
                break; // pick the highest priority ready task
            }
        }
        Step step;
        step.unit_time_ = time;
        step.task_ = selectedId;
        timeline.push_back(step);

        if (selectedId != -1) 
            remainingCapacity[selectedId]--;
    }

    // Compute utilization factor
    double utilization = 0.0;
    for (const Task& task : tasks) {
        if (task.period() > 0)
            utilization += (double)task.capacity() / task.period();
    }

    // DM schedulability test
    int n = tasks.size();
    double bound = n * (pow(2.0, 1.0 / n) - 1);

    // Fill simulation result
    sim.setName("Deadline Monotonic");
    sim.setAlgorithm(Algorithm::DeadlineMonotonic);
    sim.setTimeline(timeline);
    sim.setUtilization(utilization);

    // Simplified schedulability check
    sim.setSchedulable(utilization <= bound);

    return sim;
}


// Selects and executes the requested scheduling algorithm and returns
// the resulting simulation
Simulation Scheduler::run(Algorithm algorithm, QList<Task> tasks) {
    switch (algorithm) {
        case Algorithm::RateMonotonic:
            return RM(tasks);

        case Algorithm::EarliestDeadlineFirst:
            return EDF(tasks);

        case Algorithm::LeastLaxityFirst:
            return LLF(tasks);

        case Algorithm::DeadlineMonotonic:
            return DM(tasks);
    }

    Simulation sim;
    sim.setName("Not implemented");
    sim.setSchedulable(false);
    return sim;
}

QVector<double> Simulation::getTimelineTicks() const {
        QVector<double> ticks;
        for(const Step &s : timeline_) {
            if (s.task_ != -1) // Only include ticks where a task is running
            ticks << static_cast<double>(s.unit_time_);
        }
        return ticks;
}

QVector<double> Simulation::getTimelineValues() const {
        QVector<double> values;
        for(const Step &s : timeline_) {
            if(s.task_ != -1) // Only include values where a task is running
            values << static_cast<double>(s.task_);
        }
        return values;
}

