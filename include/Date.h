#pragma once

#include <string>

class Date {
public:
    int y{0};
    int m{0};
    int d{0};

    Date() = default;
    Date(int year, int month, int day);

    static bool isLeapYear(int year);
    static int daysInMonth(int year, int month);

    bool isValid() const;
    std::string toString() const;
    static Date parse(const std::string& s);

    long toDays() const;
    bool operator<(const Date& other) const;
    bool operator<=(const Date& other) const;

    /** Пересечение полуинтервалов [a1,a2) и [b1,b2). */
    static bool overlap(const Date& a1, const Date& a2, const Date& b1, const Date& b2);
};
