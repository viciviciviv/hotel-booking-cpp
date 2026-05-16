#include "Date.h"

#include <cstdio>
#include <sstream>
#include <iomanip>
#include <stdexcept>

Date::Date(int year, int month, int day)
    : y(year)
    , m(month)
    , d(day) {}

bool Date::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date::daysInMonth(int year, int month) {
    static const int mdays[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12)
        return 0;
    int days = mdays[month];
    if (month == 2 && isLeapYear(year))
        days = 29;
    return days;
}

bool Date::isValid() const {
    if (m < 1 || m > 12 || d < 1)
        return false;
    return d <= daysInMonth(y, m);
}

std::string Date::toString() const {
    std::ostringstream ss;
    ss << std::setfill('0') << std::setw(4) << y << '-'
       << std::setw(2) << m << '-' << std::setw(2) << d;
    return ss.str();
}

Date Date::parse(const std::string& s) {
    Date dt;
    if (std::sscanf(s.c_str(), "%d-%d-%d", &dt.y, &dt.m, &dt.d) != 3)
        throw std::invalid_argument("Неверный формат даты (ожидается ГГГГ-ММ-ДД): " + s);
    if (!dt.isValid())
        throw std::invalid_argument("Некорректная дата: " + s);
    return dt;
}

long Date::toDays() const {
    int a = (14 - m) / 12;
    int y2 = y + 4800 - a;
    int m2 = m + 12 * a - 3;
    return d + (153 * m2 + 2) / 5 + 365L * y2 + y2 / 4 - y2 / 100 + y2 / 400 - 32045;
}

bool Date::operator<(const Date& other) const {
    return toDays() < other.toDays();
}

bool Date::operator<=(const Date& other) const {
    return toDays() <= other.toDays();
}

bool Date::overlap(const Date& a1, const Date& a2, const Date& b1, const Date& b2) {
    return !(a2 <= b1 || b2 <= a1);
}
