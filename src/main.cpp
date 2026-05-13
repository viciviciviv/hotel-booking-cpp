#include "../include/common.h"

int main() {
    auto rooms = loadRooms();
    auto bookings = loadBookings();

    if (rooms.empty()) {
        rooms.push_back({101, "SINGLE", 3000.0, "Single room"});
        rooms.push_back({102, "DOUBLE", 4500.0, "Double room"});
        rooms.push_back({201, "SUITE", 9000.0, "Suite"});
        saveRooms(rooms);
        std::cout << "Sample rooms created in data/rooms.json\n";
    }

    while (true) {
        std::cout << "\n=== HOTEL BOOKING ===\n";
        std::cout << "1. Show all rooms\n"
                     "2. Find available rooms\n"
                     "3. Book a room\n"
                     "4. Cancel booking\n"
                     "5. List bookings\n"
                     "6. Generate invoice\n"
                     "7. Save and exit\n"
                     "Choice: ";
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000,'\n');
            continue;
        }

        if (choice == 1) {
            std::cout << "\nRooms:\n";
            for (auto &r : rooms) {
                std::cout << "ID: " << r.id << " | " << r.type
                          << " | " << r.price << " | " << r.description << "\n";
            }

        } else if (choice == 2) {
            std::string sIn, sOut;
            std::cout << "Check-in (YYYY-MM-DD): "; std::cin >> sIn;
            std::cout << "Check-out (YYYY-MM-DD): "; std::cin >> sOut;
            Date in = parseDate(sIn), out = parseDate(sOut);
            if (!validDate(in) || !validDate(out) || !dateLess(in, out)) {
                std::cout << "Invalid dates\n"; continue;
            }
            auto avail = findAvailableRoomIds(rooms, bookings, in, out);
            if (avail.empty()) std::cout << "No available rooms for these dates\n";
            else {
                std::cout << "Available rooms: ";
                for (int id: avail) std::cout << id << " ";
                std::cout << "\n";
            }

        } else if (choice == 3) {
            int roomId; std::string sIn, sOut; std::string client;
            std::cout << "Room ID: "; std::cin >> roomId;
            std::cout << "Check-in (YYYY-MM-DD): "; std::cin >> sIn;
            std::cout << "Check-out (YYYY-MM-DD): "; std::cin >> sOut;
            std::cout << "Client name: "; std::cin.ignore(); std::getline(std::cin, client);

            Date in = parseDate(sIn), out = parseDate(sOut);
            if (!validDate(in) || !validDate(out) || !dateLess(in, out)) {
                std::cout << "Invalid dates\n"; continue;
            }
            auto roomOpt = findRoomById(rooms, roomId);
            if (!roomOpt) { std::cout << "Room not found\n"; continue; }

            auto avail = findAvailableRoomIds(rooms, bookings, in, out);
            if (std::find(avail.begin(), avail.end(), roomId) == avail.end()) {
                std::cout << "Room is not available for these dates\n"; continue;
            }

            Booking b;
            b.id = nextBookingId(bookings);
            b.roomId = roomId;
            b.checkIn = in;
            b.checkOut = out;
            b.client = client;
            bookings.push_back(b);
            saveBookings(bookings);

            double cost = calcCost(*roomOpt, in, out);
            std::cout << "Booking created, ID: " << b.id
                      << ". Total cost: " << cost << " RUB\n";

        } else if (choice == 4) {
            int bid; std::cout << "Booking ID to cancel: "; std::cin >> bid;
            auto it = std::remove_if(bookings.begin(), bookings.end(),
                                     [&](const Booking& b){ return b.id==bid; });
            if (it == bookings.end()) {
                std::cout << "Booking not found\n";
            } else {
                bookings.erase(it, bookings.end());
                saveBookings(bookings);
                std::cout << "Booking cancelled\n";
            }

        } else if (choice == 5) {
            std::cout << "\nBookings:\n";
            for (auto &b: bookings) {
                std::cout << "ID: " << b.id << " | room: " << b.roomId
                          << " | " << dateToString(b.checkIn)
                          << " -> " << dateToString(b.checkOut)
                          << " | client: " << b.client << "\n";
            }

        } else if (choice == 6) {
            int bid; std::cout << "Booking ID for invoice: "; std::cin >> bid;
            auto it = std::find_if(bookings.begin(), bookings.end(),
                                   [&](const Booking& b){ return b.id==bid; });
            if (it == bookings.end()) { std::cout << "Booking not found\n"; continue; }
            auto roomOpt = findRoomById(rooms, it->roomId);
            if (!roomOpt) { std::cout << "Room not found\n"; continue; }

            double cost = calcCost(*roomOpt, it->checkIn, it->checkOut);
            std::string fname = "data/invoice_" + std::to_string(it->id) + ".txt";
            std::ofstream f(fname);
            f << "Invoice\n";
            f << "Booking ID: " << it->id << "\n";
            f << "Client: " << it->client << "\n";
            f << "Room: " << it->roomId << " (" << roomOpt->type << ")\n";
            f << "Period: " << dateToString(it->checkIn) << " - "
              << dateToString(it->checkOut) << "\n";
            f << "Total: " << cost << " RUB\n";
            f.close();
            std::cout << "Invoice saved to " << fname << "\n";

        } else if (choice == 7) {
            saveRooms(rooms);
            saveBookings(bookings);
            std::cout << "Saved. Exit.\n";
            break;

        } else {
            std::cout << "Invalid choice\n";
        }
    }
    return 0;
}