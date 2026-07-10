#ifndef PROJECT_H
#define PROJECT_H

#include "Task.h"
#include <vector>
#include <stack>

class Project {
private:
    std::vector<Task> tasks;
    std::stack<std::vector<Task>> history;

    void printTable(const std::vector<std::pair<int, Task>>& indexedTasks) const;

public:
    void saveState();
    void addTask(const Task& t);
    void removeTask(int index);
<<<<<<< HEAD
    void updateTask(int index, const Task& t);
=======
>>>>>>> b7e5022c9a89348dea1dd388ccc317d489b060db
    bool extendTask(int index);
    void sortTasks();
    void undo();
    void displayTasks();
    void displayTasksTable() const;
    void displayTasksPaginated(int tasksPerPage = 5) const;
    void displayTop10Deadline() const;
    int size() const;
};

#endif // PROJECT_H
