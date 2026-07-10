#include "Project.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

void Project::saveState() {
    history.push(tasks);
}

void Project::addTask(const Task& t) {
    saveState();
    tasks.push_back(t);
}

void Project::removeTask(int index) {
    if(index < 0 || index >= tasks.size()) {
        cout << "Vi tri khong hop le!\n";
        return;
    }

    saveState();
    tasks.erase(tasks.begin() + index);
}
<<<<<<< HEAD
void Project::updateTask(int index, const Task& t)
{
    if (index < 0 || index >= tasks.size())
        throw out_of_range("Vi tri khong hop le");

    saveState();        // để Undo hoạt động
    tasks[index] = t;
}
=======

>>>>>>> b7e5022c9a89348dea1dd388ccc317d489b060db
bool Project::extendTask(int index) {
    if(index < 0 || index >= tasks.size()) {
        cout << "Vi tri khong hop le!\n";
        return false;
    }

    saveState();
    ++tasks[index];
    return true;
}

void Project::sortTasks() {
    saveState();
    sort(tasks.begin(), tasks.end());
}

void Project::undo() {
    if(history.empty()) {
        cout << "Khong co thao tac de undo!\n";
        return;
    }

    tasks = history.top();
    history.pop();
    cout << "Da undo thanh cong!\n";
}

void Project::displayTasks() {
    if(tasks.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }

    for(int i = 0; i < tasks.size(); i++) {
        cout << "Task #" << i << endl;
        tasks[i].display();
    }
}

int Project::size() const {
    return tasks.size();
}

void Project::printTable(const vector<pair<int, Task>>& indexedTasks) const {
    if (indexedTasks.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }

    auto printBorder = []() {
        cout << "+" << string(5, '-')
             << "+" << string(25, '-')
             << "+" << string(12, '-')
             << "+" << string(12, '-')
             << "+" << string(9, '-')
             << "+" << string(15, '-')
             << "+" << string(18, '-') << "+\n";
    };

    printBorder();
    cout << "| " << setw(3) << left << "ID"
         << " | " << setw(23) << left << "Ten Task"
         << " | " << setw(10) << left << "Bat Dau"
         << " | " << setw(10) << left << "Deadline"
         << " | " << setw(7) << left << "Uu Tien"
         << " | " << setw(13) << left << "Urgency"
         << " | " << setw(16) << left << "Trang Thai" << " |\n";
    printBorder();

    for (const auto& p : indexedTasks) {
        int id = p.first;
        const Task& t = p.second;
        string statusStr = t.isCompleted() ? "Hoan thanh" : "Chua hoan thanh";
        
        cout << "| " << setw(3) << left << id
             << " | " << setw(23) << left << t.getName()
             << " | " << setw(10) << left << t.getStartDate().toString()
             << " | " << setw(10) << left << t.getDeadline().toString()
             << " | " << setw(7) << left << t.getPriority()
             << " | " << setw(13) << left << t.urgencyScore()
             << " | " << setw(16) << left << statusStr << " |\n";
    }
    printBorder();
}

void Project::displayTasksTable() const {
    if (tasks.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }
    vector<pair<int, Task>> allTasks;
    for (int i = 0; i < tasks.size(); ++i) {
        allTasks.push_back({i, tasks[i]});
    }
    printTable(allTasks);
}

void Project::displayTasksPaginated(int tasksPerPage) const {
    if (tasks.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }
    
    int totalTasks = tasks.size();
    int totalPages = (totalTasks + tasksPerPage - 1) / tasksPerPage;
    int currentPage = 1;
    
    char choice;
    do {
        int startIndex = (currentPage - 1) * tasksPerPage;
        int endIndex = min(startIndex + tasksPerPage, totalTasks);
        
        vector<pair<int, Task>> pageTasks;
        for (int i = startIndex; i < endIndex; ++i) {
            pageTasks.push_back({i, tasks[i]});
        }
        
        cout << "\n--- TRANG " << currentPage << " / " << totalPages << " ---\n";
        printTable(pageTasks);
        
        cout << "[n] Trang ke tiep | [p] Trang truoc | [q] Thoat phan trang\n";
        cout << "Lua chon cua ban: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == 'n' || choice == 'N') {
            if (currentPage < totalPages) {
                currentPage++;
            } else {
                cout << "Ban dang o trang cuoi cung!\n";
            }
        } else if (choice == 'p' || choice == 'P') {
            if (currentPage > 1) {
                currentPage--;
            } else {
                cout << "Ban dang o trang dau tien!\n";
            }
        }
    } while (choice != 'q' && choice != 'Q');
}

void Project::displayTop10Deadline() const {
    if (tasks.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }
    vector<pair<int, Task>> temp;
    for (int i = 0; i < tasks.size(); ++i) {
        temp.push_back({i, tasks[i]});
    }
    
    sort(temp.begin(), temp.end(), [](const pair<int, Task>& a, const pair<int, Task>& b) {
        return a.second.getDeadline() < b.second.getDeadline();
    });
    
    vector<pair<int, Task>> top10;
    for (int i = 0; i < min(10, (int)temp.size()); ++i) {
        top10.push_back(temp[i]);
    }
    
    cout << "\n--- TOP 10 DEADLINE SAP TOI ---\n";
    printTable(top10);
}
