#pragma once

#include <QWidget>

#include "Room.h"

class QLabel;
class QPushButton;

class RoomCardWidget : public QWidget {
    Q_OBJECT

public:
    explicit RoomCardWidget(const Room& room, QWidget* parent = nullptr);

signals:
    void bookClicked(int roomId);

private:
    int roomId_{0};
};
