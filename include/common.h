#pragma once

/** Совместимость: подключает основные заголовки и функции прежнего API. */
#include <optional>
#include <vector>

#include "Booking.h"
#include "Date.h"
#include "Hotel.h"
#include "Room.h"
#include "Storage.h"

inline std::string dateToString(const Date& dt) { return dt.toString(); }
inline Date parseDate(const std::string& s) { return Date::parse(s); }
inline bool validDate(const Date& dt) { return dt.isValid(); }
inline bool dateLess(const Date& a, const Date& b) { return a < b; }
inline bool dateOverlap(const Date& a1, const Date& a2, const Date& b1, const Date& b2) {
    return Date::overlap(a1, a2, b1, b2);
}

inline int nextBookingId(const std::vector<Booking>& bs) {
    int maxId = 0;
    for (const auto& b : bs)
        if (b.id > maxId)
            maxId = b.id;
    return maxId + 1;
}

inline std::optional<Room> findRoomById(const std::vector<Room>& rooms, int id) {
    for (const auto& r : rooms)
        if (r.id == id)
            return r;
    return std::nullopt;
}

inline std::vector<int> findAvailableRoomIds(const std::vector<Room>& rooms,
                                             const std::vector<Booking>& bookings,
                                             const Date& in, const Date& out) {
    std::vector<int> res;
    for (const auto& r : rooms) {
        bool ok = true;
        for (const auto& b : bookings) {
            if (b.roomId == r.id && b.overlaps(in, out)) {
                ok = false;
                break;
            }
        }
        if (ok)
            res.push_back(r.id);
    }
    return res;
}

inline double calcCost(const Room& r, const Date& in, const Date& out) {
    long days = out.toDays() - in.toDays();
    if (days < 0)
        days = 0;
    return days * r.price;
}
