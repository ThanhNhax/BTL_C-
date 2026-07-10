#include "Project.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// Safe integer input function
int getSafeInt(const string& prompt, int minVal = -1, int maxVal = -1) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            if ((minVal != -1 && val < minVal) || (maxVal != -1 && val > maxVal)) {
                cout << "Gia tri phai nam trong khoang [" << minVal << ", " << maxVal << "]. Vui long nhap lai!\n";
                continue;
            }
            return val;
        } else {
            cout << "Kieu du lieu khong hop le! Vui long nhap mot so nguyen.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Safe date input function
Date getSafeDate(const string& prompt) {
    int d, m, y;
    while (true) {
        cout << prompt;
        if (cin >> d >> m >> y) {
            if (Date::isValidDate(d, m, y)) {
                return Date(d, m, y);
            }
            cout << "Ngay/thang/nam khong ton tai trong thuc te! Vui long nhap lai.\n";
        } else {
            cout << "Dinh dang khong hop le! Vui long nhap 3 so nguyen (Ngay Thang Nam).\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    srand(time(0));
    Project project;
    int choice;

    do {
        cout << "\n========== CHRONOS ==========\n";
        cout << "1. Them task\n";
        cout << "2. Xoa task\n";
        cout << "3. Hien thi task\n";
        cout << "4. Sap xep task\n";
<<<<<<< HEAD
        cout << "5. cap nhat task\n";
        cout << "6. Gia han deadline (+1 ngay)\n";
        cout << "7. Undo\n";
        cout << "8. Test nghich ly thoi gian\n";
        cout << "9. Them 10000 task\n";
=======
        cout << "5. Gia han deadline (+1 ngay)\n";
        cout << "6. Undo\n";
        cout << "7. Test nghich ly thoi gian\n";
        cout << "8. Them 10000 task\n";
>>>>>>> b7e5022c9a89348dea1dd388ccc317d489b060db
        cout << "0. Thoat\n";
        
        choice = getSafeInt("Lua chon: ");

        switch(choice) {
        case 1:
        {
            string name;
            int priority;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ten task: ";
            getline(cin, name);

            Date start = getSafeDate("Ngay bat dau (d m y): ");
            Date end = getSafeDate("Deadline (d m y): ");
            priority = getSafeInt("Uu tien (1-10): ", 1, 10);

            try {
                Task t(name, start, end, priority);
                project.addTask(t);
                cout << "Them thanh cong!\n";
            }
            catch(exception& e) {
                cout << "Loi: " << e.what() << endl;
            }
            break;
        }

        case 2:
        {
            if (project.size() == 0) {
                cout << "Danh sach rong! Khong co task de xoa.\n";
                break;
            }
            int index = getSafeInt("Nhap vi tri can xoa: ", 0, project.size() - 1);
            project.removeTask(index);
            break;
        }

        case 3:
        {
            if (project.size() == 0) {
                cout << "Danh sach rong!\n";
                break;
            }
            int showChoice = getSafeInt(
                "\n--- MENU HIEN THI TASK ---\n"
                "1. Hien thi toan bo (Dang bang)\n"
                "2. Phan trang danh sach task\n"
                "3. Top 10 deadline sap toi\n"
                "0. Quay lai\n"
                "Lua chon: ", 0, 3
            );

            switch(showChoice) {
                case 1:
                    project.displayTasksTable();
                    break;
                case 2:
                    project.displayTasksPaginated(5);
                    break;
                case 3:
                    project.displayTop10Deadline();
                    break;
                default:
                    break;
            }
            break;
        }

        case 4:
        {
            project.sortTasks();
            cout << "Da sap xep!\n";
            break;
        }

<<<<<<< HEAD
         case 5:
        {
    if (project.size() == 0) {
        cout << "Danh sach rong!\n";
        break;
    }

    int index = getSafeInt("Nhap vi tri task can cap nhat: ", 0, project.size() - 1);

    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Ten moi: ";
    getline(cin, name);

    Date start = getSafeDate("Ngay bat dau moi (d m y): ");
    Date end = getSafeDate("Deadline moi (d m y): ");
    int priority = getSafeInt("Uu tien moi (1-10): ", 1, 10);

    Task t(name, start, end, priority);
    project.updateTask(index, t);

    cout << "Cap nhat thanh cong!\n";
    break;
}
        case 6:
=======
        case 5:
>>>>>>> b7e5022c9a89348dea1dd388ccc317d489b060db
        {
            if (project.size() == 0) {
                cout << "Danh sach rong! Khong co task de gia han.\n";
                break;
            }
            int index = getSafeInt("Nhap vi tri task: ", 0, project.size() - 1);
            if (project.extendTask(index)) {
                cout << "Da gia han 1 ngay!\n";
            }
            break;
        }

<<<<<<< HEAD
        case 7:
=======
        case 6:
>>>>>>> b7e5022c9a89348dea1dd388ccc317d489b060db
        {
            project.undo();
            break;
        }

<<<<<<< HEAD
        case 8:
=======
        case 7:
>>>>>>> b7e5022c9a89348dea1dd388ccc317d489b060db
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
                cout << "Loi bat duoc: " << e.what() << endl;
            }
            break;
        }

<<<<<<< HEAD
        case 9:
=======
        case 8:
>>>>>>> b7e5022c9a89348dea1dd388ccc317d489b060db
        {
            for(int i = 1; i <= 10000; i++) {
                // Tao ngay bat dau ngau nhien trong nam 2026
                int startMonth = rand() % 12 + 1;
                Date start(1, startMonth, 2026);
                int daysInM = start.daysInMonth();
                start.day = rand() % daysInM + 1;

                // Tao deadline ngau nhien cach ngay bat dau tu 1 den 90 ngay
                Date end = start;
                int daysToAdd = rand() % 90 + 1;
                for (int d = 0; d < daysToAdd; ++d) {
                    end.nextDay();
                }

                Task t(
                    "Task_" + to_string(i),
                    start,
                    end,
                    (rand() % 10) + 1
                );
                project.addTask(t);
            }

            cout << "Da them 10000 task ngau nhien thanh cong!\n";
            cout << "Tong so task: " << project.size() << endl;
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
