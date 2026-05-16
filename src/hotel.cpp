#include "Hotel.h"

#include "Storage.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

int Hotel::nextBookingId() const {
    int maxId = 0;
    for (const auto& b : bookings_)
        if (b.id > maxId)
            maxId = b.id;
    return maxId + 1;
}

void Hotel::load() {
    try {
        rooms_ = loadRooms();
        bookings_ = loadBookings();
    } catch (const std::exception& ex) {
        rooms_.clear();
        bookings_.clear();
        throw std::runtime_error(std::string("Ошибка загрузки данных: ") + ex.what());
    }
}

void Hotel::save() const {
    saveRooms(rooms_);
    saveBookings(bookings_);
}

void Hotel::ensureSampleRooms() {
    if (!rooms_.empty())
        return;
    rooms_.push_back({101, "SINGLE", 3000.0, "Одноместный номер"});
    rooms_.push_back({102, "DOUBLE", 4500.0, "Двухместный номер"});
    rooms_.push_back({201, "SUITE", 9000.0, "Люкс"});
    save();
}

std::vector<Room> Hotel::roomsSortedByPrice() const {
    auto sorted = rooms_;
    std::sort(sorted.begin(), sorted.end(), [](const Room& a, const Room& b) {
        if (a.price != b.price)
            return a.price < b.price;
        return a.id < b.id;
    });
    return sorted;
}

std::string Hotel::roomStatus(int roomId, const Date& in, const Date& out) const {
    if (!findRoomById(roomId))
        return "не найден";
    for (const auto& b : bookings_) {
        if (b.roomId == roomId && b.overlaps(in, out))
            return "занят";
    }
    return "свободен";
}

std::vector<int> Hotel::findAvailable(const Date& in, const Date& out) const {
    std::vector<int> result;
    for (const auto& r : rooms_) {
        bool free = true;
        for (const auto& b : bookings_) {
            if (b.roomId == r.id && b.overlaps(in, out)) {
                free = false;
                break;
            }
        }
        if (free)
            result.push_back(r.id);
    }
    return result;
}

std::optional<Room> Hotel::findRoomById(int id) const {
    for (const auto& r : rooms_)
        if (r.id == id)
            return r;
    return std::nullopt;
}

std::optional<int> Hotel::bookRoom(int roomId, const Date& in, const Date& out,
                                   const std::string& client) {
    if (!in.isValid() || !out.isValid() || !(in < out))
        return std::nullopt;

    if (!findRoomById(roomId))
        return std::nullopt;

    auto avail = findAvailable(in, out);
    if (std::find(avail.begin(), avail.end(), roomId) == avail.end())
        return std::nullopt;

    Booking b;
    b.id = nextBookingId();
    b.roomId = roomId;
    b.checkIn = in;
    b.checkOut = out;
    b.client = client;
    bookings_.push_back(b);
    save();
    return b.id;
}

bool Hotel::cancelBooking(int bookingId) {
    const auto it = std::remove_if(
        bookings_.begin(), bookings_.end(),
        [bookingId](const Booking& b) { return b.id == bookingId; });
    if (it == bookings_.end())
        return false;
    bookings_.erase(it, bookings_.end());
    save();
    return true;
}

double Hotel::calcCost(const Room& room, const Date& in, const Date& out) const {
    long days = out.toDays() - in.toDays();
    if (days < 0)
        days = 0;
    return days * room.price;
}

double Hotel::calcCost(int roomId, const Date& in, const Date& out) const {
    auto room = findRoomById(roomId);
    if (!room)
        return 0.0;
    return calcCost(*room, in, out);
}

double Hotel::occupancyPercent(const Date& in, const Date& out) const {
    if (rooms_.empty())
        return 0.0;
    int busy = 0;
    for (const auto& r : rooms_) {
        if (roomStatus(r.id, in, out) == "занят")
            ++busy;
    }
    return 100.0 * busy / static_cast<double>(rooms_.size());
}

bool Hotel::exportInvoice(int bookingId, const std::string& filePath) const {
    const auto it = std::find_if(
        bookings_.begin(), bookings_.end(),
        [bookingId](const Booking& b) { return b.id == bookingId; });
    if (it == bookings_.end())
        return false;

    const auto room = findRoomById(it->roomId);
    if (!room)
        return false;

    const double cost = calcCost(*room, it->checkIn, it->checkOut);
    std::ofstream f(filePath);
    if (!f)
        return false;

    f << "Счёт\n"
      << "№ брони: " << it->id << "\n"
      << "Клиент: " << it->client << "\n"
      << "Номер: " << it->roomId << " (" << room->type << ")\n"
      << "Период: " << it->checkIn.toString() << " - " << it->checkOut.toString() << "\n"
      << "Итого: " << cost << " руб.\n";
    return true;
}
