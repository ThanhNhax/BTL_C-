#ifndef TASK_H
#define TASK_H

#include "Date.h"
#include <string>

class Task {
private:
    std::string name;
    Date startDate;
    Date deadline;
    int priority;
    bool completed;

public:
    Task();
    Task(std::string n, Date start, Date end, int p);

    std::string getName() const;
    int getPriority() const;
    Date getStartDate() const;
    Date getDeadline() const;
    void markCompleted();
    bool isCompleted() const;
    double urgencyScore() const;

    bool operator<(const Task& other) const;
    Task& operator++();

    void display() const;
};

#endif // TASK_H
