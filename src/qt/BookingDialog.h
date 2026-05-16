#pragma once

#include <QDialog>

#include "Date.h"
#include "Room.h"

class QDateEdit;
class QLineEdit;

class BookingDialog : public QDialog {
    Q_OBJECT

public:
    BookingDialog(const Room& room, const QString& clientDefault, QWidget* parent = nullptr);

    Date checkIn() const;
    Date checkOut() const;
    QString clientName() const;
    double totalCost() const;

private:
    Room room_;
    QDateEdit* checkIn_{nullptr};
    QDateEdit* checkOut_{nullptr};
    QLineEdit* client_{nullptr};
    class QLabel* totalLabel_{nullptr};
};
