#include "../include/common.h"

int nextBookingId(const std::vector<Booking>& bs) {
    int maxid = 0;
    for (auto &b: bs) if (b.id > maxid) maxid = b.id;
    return maxid + 1;
}

std::optional<Room> findRoomById(const std::vector<Room>& rooms, int id) {
    for (auto &r: rooms) if (r.id == id) return r;
    return std::nullopt;
}

std::vector<int> findAvailableRoomIds(const std::vector<Room>& rooms,
                                      const std::vector<Booking>& bookings,
                                      const Date& in, const Date& out) {
    std::vector<int> res;
    for (auto &r : rooms) {
        bool ok = true;
        for (auto &b : bookings) {
            if (b.roomId != r.id) continue;
            if (dateOverlap(b.checkIn, b.checkOut, in, out)) {
                ok = false;
                break;
            }
        }
        if (ok) res.push_back(r.id);
    }
    return res;
}

double calcCost(const Room& r, const Date& in, const Date& out) {
    long days = dateToDays(out) - dateToDays(in);
    if (days < 0) days = 0;
    return days * r.price;
}