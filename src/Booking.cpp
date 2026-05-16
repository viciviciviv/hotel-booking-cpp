#include "Booking.h"

bool Booking::overlaps(const Date& in, const Date& out) const {
    return Date::overlap(checkIn, checkOut, in, out);
}

bool Booking::overlaps(const Booking& other) const {
    if (roomId != other.roomId)
        return false;
    return Date::overlap(checkIn, checkOut, other.checkIn, other.checkOut);
}
