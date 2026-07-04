
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <stdexcept>
#include <string>

using namespace std;

// ====================== DATE ======================
class Date {
public:
    int day;
    int month;
    int year;

    Date(int d = 1, int m = 1, int y = 2025) {
        day = d;
        month = m;
        year = y;
    }

    bool isLeapYear() const {
        return (year % 400 == 0) ||
               (year % 4 == 0 && year % 100 != 0);
    }

    int daysInMonth() const {
        switch(month) {
            case 1: case 3: case 5: case 7:
            case 8: case 10: case 12:
                return 31;

            case 4: case 6: case 9: case 11:
                return 30;

            case 2:
                return isLeapYear() ? 29 : 28;
        }
        return 30;
    }

    void nextDay() {
        day++;

        if(day > daysInMonth()) {
            day = 1;
            month++;

            if(month > 12) {
                month = 1;
                year++;
            }
        }
    }

    bool operator<(const Date& other) const {
        if(year != other.year)
            return year < other.year;

        if(month != other.month)
            return month < other.month;

        return day < other.day;
    }

    bool operator>(const Date& other) const {
        return other < *this;
    }

    bool operator==(const Date& other) const {
        return day == other.day &&
               month == other.month &&
               year == other.year;
    }

    void display() const {
        cout << day << "/"
             << month << "/"
             << year;
    }
};

// ====================== TASK ======================
class Task {
private:
    string name;
    Date startDate;
    Date deadline;
    int priority;
    bool completed;

public:
    Task() {
        name = "Unknown";
        priority = 1;
        completed = false;
    }

    Task(string n,
         Date start,
         Date end,
         int p)
    {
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

    string getName() const {
        return name;
    }

    int getPriority() const {
        return priority;
    }

    Date getDeadline() const {
        return deadline;
    }

    void markCompleted() {
        completed = true;
    }

    double urgencyScore() const {
        return priority * 10.0;
    }

    // operator <
    bool operator<(const Task& other) const {

        if(priority != other.priority)
            return priority > other.priority;

        return deadline < other.deadline;
    }

    // operator ++
    Task& operator++() {
        deadline.nextDay();
        return *this;
    }

    void display() const {

        cout << "Ten: " << name << endl;

        cout << "Bat dau: ";
        startDate.display();

        cout << endl;

        cout << "Deadline: ";
        deadline.display();

        cout << endl;

        cout << "Uu tien: "
             << priority
             << endl;

        cout << "Urgency Score: "
             << urgencyScore()
             << endl;

        cout << "Trang thai: "
             << (completed ?
                "Hoan thanh" :
                "Chua hoan thanh")
             << endl;

        cout << "---------------------\n";
    }
};

// ====================== PROJECT ======================
class Project {
private:

    vector<Task> tasks;
    stack<vector<Task>> history;

public:

    void saveState() {
        history.push(tasks);
    }

    void addTask(const Task& t) {
        saveState();
        tasks.push_back(t);
    }

    void removeTask(int index) {

        if(index < 0 ||
           index >= tasks.size())
        {
            cout << "Vi tri khong hop le!\n";
            return;
        }

        saveState();

        tasks.erase(tasks.begin() + index);
    }

    void extendTask(int index) {

        if(index < 0 ||
           index >= tasks.size())
        {
            cout << "Vi tri khong hop le!\n";
            return;
        }

        saveState();

        ++tasks[index];
    }

    void sortTasks() {
        saveState();

        sort(tasks.begin(),
             tasks.end());
    }

    void undo() {

        if(history.empty()) {
            cout << "Khong co thao tac de undo!\n";
            return;
        }

        tasks = history.top();
        history.pop();

        cout << "Da undo thanh cong!\n";
    }

    void displayTasks() {

        if(tasks.empty()) {
            cout << "Danh sach rong!\n";
            return;
        }

        for(int i = 0;
            i < tasks.size();
            i++)
        {
            cout << "Task #"
                 << i
                 << endl;

            tasks[i].display();
        }
    }

    int size() const {
        return tasks.size();
    }
};

// ====================== MAIN ======================
int main() {

    Project project;

    int choice;

    do {

        cout << "\n========== CHRONOS ==========\n";
        cout << "1. Them task\n";
        cout << "2. Xoa task\n";
        cout << "3. Hien thi task\n";
        cout << "4. Sap xep task\n";
        cout << "5. Gia han deadline (+1 ngay)\n";
        cout << "6. Undo\n";
        cout << "7. Test nghich ly thoi gian\n";
        cout << "8. Them 10000 task\n";
        cout << "0. Thoat\n";
        cout << "Lua chon: ";

        cin >> choice;

        switch(choice) {

        case 1:
        {
            string name;
            int sd, sm, sy;
            int ed, em, ey;
            int priority;

            cin.ignore();

            cout << "Ten task: ";
            getline(cin, name);

            cout << "Ngay bat dau (d m y): ";
            cin >> sd >> sm >> sy;

            cout << "Deadline (d m y): ";
            cin >> ed >> em >> ey;

            cout << "Uu tien (1-10): ";
            cin >> priority;

            try {

                Task t(
                    name,
                    Date(sd, sm, sy),
                    Date(ed, em, ey),
                    priority
                );

                project.addTask(t);

                cout << "Them thanh cong!\n";
            }
            catch(exception& e) {
                cout << e.what() << endl;
            }

            break;
        }

        case 2:
        {
            int index;

            cout << "Nhap vi tri can xoa: ";
            cin >> index;

            project.removeTask(index);

            break;
        }

        case 3:
        {
            project.displayTasks();
            break;
        }

        case 4:
        {
            project.sortTasks();

            cout << "Da sap xep!\n";

            break;
        }

        case 5:
        {
            int index;

            cout << "Nhap vi tri task: ";
            cin >> index;

            project.extendTask(index);

            cout << "Da gia han 1 ngay!\n";

            break;
        }

        case 6:
        {
            project.undo();
            break;
        }

        case 7:
        {
            cout << "\n=== NGHICH LY THOI GIAN ===\n";

            try {

                Task t(
                    "Impossible Task",
                    Date(20,6,2026),
                    Date(10,6,2026),
                    10
                );
            }
            catch(exception& e) {
                cout << e.what() << endl;
            }

            break;
        }

        case 8:
        {
            Date start(1,1,2026);
            Date end(31,12,2026);

            for(int i = 1;
                i <= 10000;
                i++)
            {
                Task t(
                    "Task_" + to_string(i),
                    start,
                    end,
                    (i % 10) + 1
                );

                project.addTask(t);
            }

            cout << "Da them 10000 task thanh cong!\n";
            cout << "Tong so task: "
                 << project.size()
                 << endl;

            break;
        }

        case 0:
            cout << "Tam biet!\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while(choice != 0);

    return 0;
}

