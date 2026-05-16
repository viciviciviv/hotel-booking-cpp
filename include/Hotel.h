#pragma once

#include <optional>
#include <string>
#include <vector>

#include "Booking.h"
#include "Date.h"
#include "Room.h"

class Hotel {
public:
    void load();
    void save() const;

    void ensureSampleRooms();

    const std::vector<Room>& rooms() const { return rooms_; }
    const std::vector<Booking>& bookings() const { return bookings_; }

    std::vector<Room> roomsSortedByPrice() const;

    /** Статус номера на период: "свободен" / "занят". */
    std::string roomStatus(int roomId, const Date& in, const Date& out) const;

    std::vector<int> findAvailable(const Date& in, const Date& out) const;

    std::optional<Room> findRoomById(int id) const;

    /**
     * Бронирование с проверкой дат и пересечений.
     * @return id новой брони или nullopt при ошибке.
     */
    std::optional<int> bookRoom(int roomId, const Date& in, const Date& out, const std::string& client);

    bool cancelBooking(int bookingId);

    double calcCost(int roomId, const Date& in, const Date& out) const;
    double calcCost(const Room& room, const Date& in, const Date& out) const;

    /** Доля занятых номеров на период, %. */
    double occupancyPercent(const Date& in, const Date& out) const;

    bool exportInvoice(int bookingId, const std::string& filePath) const;

private:
    std::vector<Room> rooms_;
    std::vector<Booking> bookings_;

    int nextBookingId() const;
};
