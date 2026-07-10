#ifndef DATE_H
#define DATE_H

#include <string>

class Date {
public:
    int day;
    int month;
    int year;

    Date(int d = 1, int m = 1, int y = 2025);

    bool isLeapYear() const;
    int daysInMonth() const;
    void nextDay();

    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator==(const Date& other) const;

    void display() const;
    std::string toString() const;
    static bool isValidDate(int d, int m, int y);
};

#endif // DATE_H
