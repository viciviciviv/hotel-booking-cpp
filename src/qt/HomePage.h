#pragma once

#include <QLabel>
#include <QWidget>
#include <vector>

#include "Booking.h"
#include "Room.h"

class QLineEdit;
class QVBoxLayout;

class HomePage : public QWidget {
    Q_OBJECT

public:
    explicit HomePage(QWidget* parent = nullptr);

    void setUserName(const QString& name);
    void setRooms(const std::vector<Room>& rooms);
    void setBookings(const std::vector<Booking>& bookings);

signals:
    void bookRoomRequested(int roomId);

private slots:
    void applySearch(const QString& text);
    void rebuildFeed();

private:
    void clearFeed();

    std::vector<Room> rooms_;
    std::vector<Room> filtered_;
    std::vector<Booking> bookings_;

    QLineEdit* search_{nullptr};
    QVBoxLayout* feedLayout_{nullptr};
    QLabel* profileLabel_{nullptr};
    QString userName_;
};
