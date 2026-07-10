#include "Date.h"
#include <iostream>

using namespace std;

#include <stdexcept>

Date::Date(int d, int m, int y) {
    if (!isValidDate(d, m, y)) {
        throw invalid_argument("Ngay thang nam khong hop le trong thuc te!");
    }
    day = d;
    month = m;
    year = y;
}

bool Date::isLeapYear() const {
    return (year % 400 == 0) ||
           (year % 4 == 0 && year % 100 != 0);
}

int Date::daysInMonth() const {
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

void Date::nextDay() {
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

bool Date::operator<(const Date& other) const {
    if(year != other.year)
        return year < other.year;

    if(month != other.month)
        return month < other.month;

    return day < other.day;
}

bool Date::operator>(const Date& other) const {
    return other < *this;
}

bool Date::operator==(const Date& other) const {
    return day == other.day &&
           month == other.month &&
           year == other.year;
}

void Date::display() const {
    cout << day << "/"
         << month << "/"
         << year;
}

string Date::toString() const {
    return to_string(day) + "/" + to_string(month) + "/" + to_string(year);
}

bool Date::isValidDate(int d, int m, int y) {
    if (y < 1) return false;
    if (m < 1 || m > 12) return false;

    int maxDays = 30;
    switch(m) {
        case 1: case 3: case 5: case 7:
        case 8: case 10: case 12:
            maxDays = 31;
            break;
        case 4: case 6: case 9: case 11:
            maxDays = 30;
            break;
        case 2: {
            bool isLeap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
            maxDays = isLeap ? 29 : 28;
            break;
        }
    }

    return d >= 1 && d <= maxDays;
}
