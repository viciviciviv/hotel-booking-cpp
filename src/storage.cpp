#include "../include/common.h"

static void ensureDataFolder() {
    if (!fs::exists("data")) {
        fs::create_directory("data");
    }
}

std::vector<Room> loadRooms() {
    ensureDataFolder();
    std::vector<Room> res;
    std::ifstream in("data/rooms.json");
    if (!in.is_open()) return res;
    json j; in >> j;
    for (auto &el : j) {
        Room r;
        r.id = el.value("id", 0);
        r.type = el.value("type", "");
        r.price = el.value("price", 0.0);
        r.description = el.value("description", "");
        res.push_back(r);
    }
    return res;
}

void saveRooms(const std::vector<Room>& rooms) {
    ensureDataFolder();
    json j = json::array();
    for (auto &r : rooms) {
        j.push_back({
            {"id", r.id},
            {"type", r.type},
            {"price", r.price},
            {"description", r.description}
        });
    }
    std::ofstream out("data/rooms.json");
    out << std::setw(4) << j;
}

std::vector<Booking> loadBookings() {
    ensureDataFolder();
    std::vector<Booking> res;
    std::ifstream in("data/bookings.json");
    if (!in.is_open()) return res;
    json j; in >> j;
    for (auto &el : j) {
        Booking b;
        b.id = el.value("id", 0);
        b.roomId = el.value("roomId", 0);
        b.checkIn = parseDate(el.value("checkIn", std::string("1970-01-01")));
        b.checkOut = parseDate(el.value("checkOut", std::string("1970-01-02")));
        b.client = el.value("client", "");
        res.push_back(b);
    }
    return res;
}

void saveBookings(const std::vector<Booking>& bookings) {
    ensureDataFolder();
    json j = json::array();
    for (auto &b : bookings) {
        j.push_back({
            {"id", b.id},
            {"roomId", b.roomId},
            {"checkIn", dateToString(b.checkIn)},
            {"checkOut", dateToString(b.checkOut)},
            {"client", b.client}
        });
    }
    std::ofstream out("data/bookings.json");
    out << std::setw(4) << j;
}