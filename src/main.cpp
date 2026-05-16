#include "Hotel.h"

#include <ctime>
#include <iostream>
#include <limits>
#include <string>

namespace {

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool readInt(int& value, const std::string& prompt) {
    std::cout << prompt;
    if (!(std::cin >> value)) {
        clearInput();
        std::cout << "Ошибка ввода числа.\n";
        return false;
    }
    return true;
}

Date readDate(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::cin >> s;
    try {
        return Date::parse(s);
    } catch (const std::exception& ex) {
        throw std::runtime_error(ex.what());
    }
}

Date todayDate() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    return Date(lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
}

Date addDays(const Date& d, int days) {
    long jd = d.toDays() + days;
    long a = jd + 32044;
    long b = (4 * a + 3) / 146097;
    long c = a - (146097 * b) / 4;
    long e = (4 * c + 3) / 1461;
    long f = c - (1461 * e) / 4;
    long g = (5 * f + 2) / 153;
    int day = static_cast<int>(f - (153 * g + 2) / 5 + 1);
    int month = static_cast<int>(g + (g < 10 ? 3 : -9));
    int year = static_cast<int>(e + b * 100 + (month <= 2 ? 1 : 0) - 4716);
    return Date(year, month, day);
}

void showRooms(const Hotel& hotel, const Date& in, const Date& out) {
    std::cout << "\nНомера (период " << in.toString() << " — " << out.toString() << "):\n";
    for (const auto& r : hotel.rooms()) {
        std::cout << "ID: " << r.id << " | " << r.type << " | " << r.price << " руб/сутки | "
                  << r.description << " | статус: " << hotel.roomStatus(r.id, in, out) << '\n';
    }
}

void findAvailable(Hotel& hotel) {
    try {
        const Date in = readDate("Заезд (ГГГГ-ММ-ДД): ");
        const Date out = readDate("Выезд (ГГГГ-ММ-ДД): ");
        if (!(in < out)) {
            std::cout << "Ошибка: дата выезда должна быть позже заезда.\n";
            return;
        }
        const auto ids = hotel.findAvailable(in, out);
        if (ids.empty())
            std::cout << "Нет свободных номеров на эти даты.\n";
        else {
            std::cout << "Свободные номера: ";
            for (int id : ids)
                std::cout << id << ' ';
            std::cout << '\n';
        }
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << '\n';
    }
}

void bookRoom(Hotel& hotel) {
    try {
        int roomId = 0;
        if (!readInt(roomId, "Номер ID: "))
            return;

        const Date in = readDate("Заезд (ГГГГ-ММ-ДД): ");
        const Date out = readDate("Выезд (ГГГГ-ММ-ДД): ");

        std::cout << "Клиент: ";
        clearInput();
        std::string client;
        std::getline(std::cin, client);
        if (client.empty()) {
            std::cout << "Ошибка: имя клиента не может быть пустым.\n";
            return;
        }

        const auto id = hotel.bookRoom(roomId, in, out, client);
        if (!id) {
            std::cout << "Не удалось забронировать (номер не найден, неверные даты или занят).\n";
            return;
        }
        std::cout << "Бронь создана, ID: " << *id
                  << ". Стоимость: " << hotel.calcCost(roomId, in, out) << " руб.\n";
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << '\n';
    }
}

void cancelBooking(Hotel& hotel) {
    int bid = 0;
    if (!readInt(bid, "ID брони для отмены: "))
        return;
    if (hotel.cancelBooking(bid))
        std::cout << "Бронирование отменено.\n";
    else
        std::cout << "Бронь не найдена.\n";
}

void listBookings(const Hotel& hotel) {
    std::cout << "\nБронирования:\n";
    if (hotel.bookings().empty()) {
        std::cout << "(пусто)\n";
        return;
    }
    for (const auto& b : hotel.bookings()) {
        std::cout << "ID: " << b.id << " | номер: " << b.roomId << " | " << b.checkIn.toString()
                  << " -> " << b.checkOut.toString() << " | клиент: " << b.client << '\n';
    }
}

void generateInvoice(Hotel& hotel) {
    int bid = 0;
    if (!readInt(bid, "ID брони для счёта: "))
        return;
    const std::string path = "data/invoice_" + std::to_string(bid) + ".txt";
    try {
        if (hotel.exportInvoice(bid, path))
            std::cout << "Счёт сохранён: " << path << '\n';
        else
            std::cout << "Бронь или номер не найдены.\n";
    } catch (const std::exception& ex) {
        std::cout << "Ошибка записи файла: " << ex.what() << '\n';
    }
}

void sortByPrice(const Hotel& hotel) {
    std::cout << "\nНомера по возрастанию цены:\n";
    for (const auto& r : hotel.roomsSortedByPrice()) {
        std::cout << "ID: " << r.id << " | " << r.type << " | " << r.price << " руб | "
                  << r.description << '\n';
    }
}

void showOccupancy(Hotel& hotel) {
    try {
        const Date in = readDate("Начало периода (ГГГГ-ММ-ДД): ");
        const Date out = readDate("Конец периода (ГГГГ-ММ-ДД): ");
        if (!(in < out)) {
            std::cout << "Ошибка: некорректный период.\n";
            return;
        }
        std::cout << "Загрузка отеля: " << hotel.occupancyPercent(in, out) << "%\n";
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << '\n';
    }
}

}  // namespace

int main() {
    Hotel hotel;
    try {
        hotel.load();
    } catch (const std::exception& ex) {
        std::cout << ex.what() << '\n';
    }
    hotel.ensureSampleRooms();

    const Date today = todayDate();
    const Date tomorrow = addDays(today, 1);

    while (true) {
        std::cout << "\n=== БРОНИРОВАНИЕ ОТЕЛЯ ===\n"
                     "1. Просмотр номеров (цена, статус)\n"
                     "2. Поиск свободных номеров\n"
                     "3. Забронировать номер\n"
                     "4. Отменить бронирование\n"
                     "5. Список бронирований\n"
                     "6. Сформировать счёт\n"
                     "7. Сортировка номеров по цене\n"
                     "8. Статистика загрузки (%)\n"
                     "9. Сохранить и выйти\n"
                     "Выбор: ";

        int choice = 0;
        if (!readInt(choice, "")) {
            continue;
        }

        try {
            if (choice == 1) {
                showRooms(hotel, today, tomorrow);
            } else if (choice == 2) {
                findAvailable(hotel);
            } else if (choice == 3) {
                bookRoom(hotel);
            } else if (choice == 4) {
                cancelBooking(hotel);
            } else if (choice == 5) {
                listBookings(hotel);
            } else if (choice == 6) {
                generateInvoice(hotel);
            } else if (choice == 7) {
                sortByPrice(hotel);
            } else if (choice == 8) {
                showOccupancy(hotel);
            } else if (choice == 9) {
                hotel.save();
                std::cout << "Данные сохранены (JSON и data/bookings.txt). Выход.\n";
                break;
            } else {
                std::cout << "Неверный пункт меню.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Ошибка: " << ex.what() << '\n';
        }
    }
    return 0;
}
