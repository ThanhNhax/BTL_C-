#include "Task.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Task::Task() {
    name = "Unknown";
    priority = 1;
    completed = false;
}

Task::Task(string n, Date start, Date end, int p) {
    if(p < 1 || p > 10)
        throw invalid_argument(
            "Do uu tien phai nam trong khoang 1-10!"
        );

    if(end < start)
        throw invalid_argument(
            "Deadline xay ra truoc ngay bat dau!"
        );

    name = n;
    startDate = start;
    deadline = end;
    priority = p;
    completed = false;
}

string Task::getName() const {
    return name;
}

int Task::getPriority() const {
    return priority;
}

Date Task::getStartDate() const {
    return startDate;
}

Date Task::getDeadline() const {
    return deadline;
}

void Task::markCompleted() {
    completed = true;
}

bool Task::isCompleted() const {
    return completed;
}

double Task::urgencyScore() const {
    return priority * 10.0;
}

bool Task::operator<(const Task& other) const {
    if(priority != other.priority)
        return priority > other.priority;

    return deadline < other.deadline;
}

Task& Task::operator++() {
    deadline.nextDay();
    return *this;
}

void Task::display() const {
    cout << "Ten: " << name << endl;
    cout << "Bat dau: ";
    startDate.display();
    cout << endl;
    cout << "Deadline: ";
    deadline.display();
    cout << endl;
    cout << "Uu tien: " << priority << endl;
    cout << "Urgency Score: " << urgencyScore() << endl;
    cout << "Trang thai: " << (completed ? "Hoan thanh" : "Chua hoan thanh") << endl;
    cout << "---------------------\n";
}
