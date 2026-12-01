#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QList>
#include <QDate>
#include <QImage>
#include <QDataStream>


// Scheduling algorithms
enum class Algorithm {
    RateMonotonic,
    EarliestDeadlineFirst,
    LeastLaxityFirst,
    DeadlineMonotonic
};


// Represents a real-time task with timing constraints
class Task {
 public:
    Task(int id = 0, QString name = "task", int period = 0, int capacity = 0, int deadline = 0)
        : id_(id),
          name_(name),
          period_(period),
          capacity_(capacity),
          deadline_(period),
          priority_(period)
     {
        // If no deadline is provided, use the period (Rate Monotonic assumption)
        if (deadline != 0)
            deadline_ = deadline;
    }
    int id() const { return id_; }
    QString name() const { return name_; }
    int period() const { return period_; }
    int capacity() const { return capacity_; }
    int deadline() const { return deadline_; }
    int priority() const { return priority_; }

    // Used for Rate Mononotic sorting
    bool operator<(const Task& other) const {
        return priority_ < other.priority();
    }
    void setId(int val) { id_ = val; }
    void setPeriod(int val) { period_ = val; }
    void setCapacity(int val) { capacity_ = val; }
    void setDeadline(int val) { deadline_ = val; }
    void setPriority(int val) { priority_ = val; }

 private:
    int id_;
    QString name_;
    int period_;   // activation period of the task
    int capacity_; // execution time required
    int deadline_; // relative deadline
    int priority_; // used for RM ordering
    int wcet_;     // Worst Case Execution Time, used for local task creation
};


// Represents one execution step in the simulation timeline
struct Step {
    int unit_time_;  // timestamp
    int task_;       // task id
};


// Serialization of Step (for saving simulation in database)
inline QDataStream& operator<<(QDataStream &s, const Step &st) {
    return s << st.unit_time_ << st.task_;
}

inline QDataStream& operator>>(QDataStream &s, Step &st) {
    return s >> st.unit_time_ >> st.task_;
}

// Serialization of Task (used for database storage)
inline QDataStream& operator<<(QDataStream &s, const Task &t) {
    return s << t.id() << t.name() << t.period() << t.capacity() << t.deadline();
}

inline QDataStream& operator>>(QDataStream &s, Task &t) {
    int id, period, capacity, deadline;
    QString name;
    s >> id >> name >> period >> capacity >> deadline;
    t = Task(id, name, period, capacity, deadline);
    return s;
}

// Stores the result of a scheduling simulation
class Simulation {
 public:
    int id() const {return id_;}
    Algorithm algorithm() const {return algorithm_; }
    QString name() const {return name_; }
    bool schedulable() const { return schedulable_; }
    double utilization_factor() const {return utilization_factor_; }
    QList<Step> timeline() const {return timeline_; }
    QDate date() const { return date_; }
    int ntask() const { return ntask_; }
    QImage image() const { return image_; }
    QVector<double> getTimelineTicks() const;
    QVector<double> getTimelineValues() const;

    // Setters used to store simulation results after scheduling execution
    void setId(int id) {id_ = id;}
    void setAlgorithm(Algorithm algorithm) { algorithm_ = algorithm; }
    void setName(const QString &name) { name_ = name; }
    void setSchedulable(bool schedulable) { schedulable_ = schedulable; }
    void setUtilization(double utilization_factor) { utilization_factor_ = utilization_factor; }
    void setDate(QDate date) {date_ = date;}
    void setTime(QTime time) {time_ = time;}
    void setNTask(const int ntask) {ntask_ = ntask;}
    void setTimeline(const QList<Step> &timeline) { timeline_ = timeline; }
    void setImage(const QImage &image) { image_ = image; }

 private:
    int id_;
    Algorithm algorithm_;
    QString name_;
    bool schedulable_;
    double utilization_factor_;
    QDate date_;
    QTime time_;
    int ntask_;
    QList<Step> timeline_;
    QImage image_;
};


// Scheduler that executes different real-time scheduling algorithms
class Scheduler {
 public:
    Simulation run(Algorithm algorithm, QList<Task> tasks);

 private:
    Simulation RM(QList<Task> tasks);
    Simulation EDF(QList<Task> tasks);
    Simulation LLF(QList<Task> tasks);
    Simulation DM(QList<Task> tasks);
    Simulation result_;
};
#endif // TASK_H
