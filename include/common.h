#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <optional>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <filesystem>
#include "nlohmann/json.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;

struct Date {
    int y, m, d;
};

inline std::string dateToString(const Date& dt) {
    std::ostringstream ss;
    ss << std::setfill('0') << std::setw(4) << dt.y << "-"
       << std::setw(2) << dt.m << "-" << std::setw(2) << dt.d;
    return ss.str();
}

inline Date parseDate(const std::string& s) {
    Date dt{};
    std::sscanf(s.c_str(), "%d-%d-%d", &dt.y, &dt.m, &dt.d);
    return dt;
}

inline bool validDate(const Date& dt) {
    if (dt.m < 1 || dt.m > 12 || dt.d < 1) return false;
    static int mdays[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    int days = mdays[dt.m];
    bool leap = (dt.y%4==0 && dt.y%100!=0) || (dt.y%400==0);
    if (dt.m==2 && leap) days = 29;
    return dt.d <= days;
}

// Преобразование даты в количество дней (через юлианский день)
inline long dateToDays(const Date& dt) {
    int a = (14 - dt.m) / 12;
    int y = dt.y + 4800 - a;
    int m = dt.m + 12 * a - 3;
    long jdn = dt.d + (153*m + 2)/5 + 365L*y + y/4 - y/100 + y/400 - 32045;
    return jdn;
}

inline bool dateLess(const Date& a, const Date& b) {
    return dateToDays(a) < dateToDays(b);
}
inline bool dateLE(const Date& a, const Date& b) {
    return dateToDays(a) <= dateToDays(b);
}

// Пересечение интервалов [a1,a2) и [b1,b2)
inline bool dateOverlap(const Date& a1, const Date& a2, const Date& b1, const Date& b2) {
    return !(dateLE(a2, b1) || dateLE(b2, a1));
}

struct Room {
    int id;
    std::string type;
    double price;
    std::string description;
};

struct Booking {
    int id;
    int roomId;
    Date checkIn;
    Date checkOut;
    std::string client;
};

// Объявления функций из .cpp
std::vector<Room> loadRooms();
void saveRooms(const std::vector<Room>&);
std::vector<Booking> loadBookings();
void saveBookings(const std::vector<Booking>&);

int nextBookingId(const std::vector<Booking>&);
std::optional<Room> findRoomById(const std::vector<Room>&, int id);
std::vector<int> findAvailableRoomIds(const std::vector<Room>&,
                                      const std::vector<Booking>&,
                                      const Date&, const Date&);
double calcCost(const Room&, const Date&, const Date&);