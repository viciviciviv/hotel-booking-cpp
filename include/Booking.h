#pragma once

#include <string>

#include "Date.h"

class Booking {
public:
    int id{0};
    int roomId{0};
    Date checkIn;
    Date checkOut;
    std::string client;

    /** Пересечение с периодом [in, out) для этого же номера. */
    bool overlaps(const Date& in, const Date& out) const;

    /** Пересечение с другой бронью (только если roomId совпадает). */
    bool overlaps(const Booking& other) const;
};
