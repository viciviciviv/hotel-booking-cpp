#pragma once

#include <vector>

#include "Booking.h"
#include "Room.h"

std::vector<Room> loadRooms();
void saveRooms(const std::vector<Room>& rooms);

std::vector<Booking> loadBookings();
void saveBookings(const std::vector<Booking>& bookings);
