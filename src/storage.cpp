#include "Storage.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#include "nlohmann/json.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;

namespace {

void ensureDataFolder() {
    if (!fs::exists("data"))
        fs::create_directory("data");
}

std::vector<std::string> split(const std::string& line, char delim) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, delim))
        parts.push_back(item);
    return parts;
}

}  // namespace

std::vector<Room> loadRooms() {
    ensureDataFolder();
    std::vector<Room> res;
    std::ifstream in("data/rooms.json");
    if (!in.is_open())
        return res;

    try {
        json j;
        in >> j;
        for (auto& el : j) {
            Room r;
            r.id = el.value("id", 0);
            r.type = el.value("type", "");
            r.price = el.value("price", 0.0);
            r.description = el.value("description", "");
            res.push_back(r);
        }
    } catch (const std::exception& ex) {
        throw std::runtime_error(std::string("Ошибка чтения rooms.json: ") + ex.what());
    }
    return res;
}

void saveRooms(const std::vector<Room>& rooms) {
    ensureDataFolder();
    json j = json::array();
    for (const auto& r : rooms) {
        j.push_back({
            {"id", r.id},
            {"type", r.type},
            {"price", r.price},
            {"description", r.description},
        });
    }
    std::ofstream out("data/rooms.json");
    if (!out)
        throw std::runtime_error("Не удалось записать data/rooms.json");
    out << std::setw(4) << j;
}

static std::vector<Booking> loadBookingsFromJson() {
    std::vector<Booking> res;
    std::ifstream in("data/bookings.json");
    if (!in.is_open())
        return res;

    json j;
    in >> j;
    for (auto& el : j) {
        Booking b;
        b.id = el.value("id", 0);
        b.roomId = el.value("roomId", 0);
        b.checkIn = Date::parse(el.value("checkIn", std::string("1970-01-01")));
        b.checkOut = Date::parse(el.value("checkOut", std::string("1970-01-02")));
        b.client = el.value("client", "");
        res.push_back(b);
    }
    return res;
}

static std::vector<Booking> loadBookingsFromText() {
    std::vector<Booking> res;
    std::ifstream in("data/bookings.txt");
    if (!in.is_open())
        return res;

    std::string line;
    int autoId = 1;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#')
            continue;

        const auto parts = split(line, '|');
        try {
            Booking b;
            if (parts.size() >= 5) {
                b.id = std::stoi(parts[0]);
                b.roomId = std::stoi(parts[1]);
                b.checkIn = Date::parse(parts[2]);
                b.checkOut = Date::parse(parts[3]);
                b.client = parts[4];
            } else if (parts.size() == 4) {
                b.id = autoId++;
                b.roomId = std::stoi(parts[0]);
                b.checkIn = Date::parse(parts[1]);
                b.checkOut = Date::parse(parts[2]);
                b.client = parts[3];
            } else {
                continue;
            }
            res.push_back(b);
        } catch (const std::exception&) {
            continue;
        }
    }
    return res;
}

std::vector<Booking> loadBookings() {
    ensureDataFolder();
    try {
        auto fromJson = loadBookingsFromJson();
        if (!fromJson.empty())
            return fromJson;
        return loadBookingsFromText();
    } catch (const std::exception&) {
        return loadBookingsFromText();
    }
}

void saveBookings(const std::vector<Booking>& bookings) {
    ensureDataFolder();

    json j = json::array();
    for (const auto& b : bookings) {
        j.push_back({
            {"id", b.id},
            {"roomId", b.roomId},
            {"checkIn", b.checkIn.toString()},
            {"checkOut", b.checkOut.toString()},
            {"client", b.client},
        });
    }
    {
        std::ofstream out("data/bookings.json");
        if (!out)
            throw std::runtime_error("Не удалось записать data/bookings.json");
        out << std::setw(4) << j;
    }

    std::ofstream txt("data/bookings.txt");
    if (!txt)
        throw std::runtime_error("Не удалось записать data/bookings.txt");
    txt << "# id|roomId|checkIn|checkOut|client\n";
    for (const auto& b : bookings) {
        txt << b.id << '|' << b.roomId << '|' << b.checkIn.toString() << '|'
            << b.checkOut.toString() << '|' << b.client << '\n';
    }
}
