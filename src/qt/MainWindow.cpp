#include "MainWindow.h"

#include "AppStyle.h"
#include "BookingDialog.h"
#include "HomePage.h"
#include "LoginPage.h"

#include <QMessageBox>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("ROOMRUSH"));
    resize(1100, 720);
    setMinimumSize(900, 600);

    loadData();

    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("AppRoot"));
    central->setStyleSheet(AppStyle::appStyleSheet());
    setCentralWidget(central);

    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);

    stack_ = new QStackedWidget(central);
    login_ = new LoginPage(stack_);
    home_ = new HomePage(stack_);
    stack_->addWidget(login_);
    stack_->addWidget(home_);
    layout->addWidget(stack_);

    connect(login_, &LoginPage::loginSucceeded, this, &MainWindow::onLogin);
    connect(home_, &HomePage::bookRoomRequested, this, &MainWindow::onBookRoom);

    stack_->setCurrentWidget(login_);
}

void MainWindow::loadData() {
    try {
        hotel_.load();
        hotel_.ensureSampleRooms();
    } catch (const std::exception& ex) {
        QMessageBox::warning(
            this, QStringLiteral("Данные"),
            QString::fromUtf8(ex.what()));
    }
}

void MainWindow::onLogin(const QString& email) {
    userEmail_ = email;
    refreshHome();
    const QString display = userEmail_.contains(QLatin1Char('@'))
                                ? userEmail_.left(userEmail_.indexOf(QLatin1Char('@')))
                                : userEmail_;
    home_->setUserName(display.isEmpty() ? QStringLiteral("vicivicivivchik") : display);
    stack_->setCurrentWidget(home_);
}

void MainWindow::refreshHome() {
    try {
        hotel_.load();
    } catch (...) {
    }
    home_->setRooms(hotel_.rooms());
    home_->setBookings(hotel_.bookings());
}

void MainWindow::onBookRoom(int roomId) {
    const auto roomOpt = hotel_.findRoomById(roomId);
    if (!roomOpt) {
        QMessageBox::warning(this, QStringLiteral("Бронирование"), QStringLiteral("Номер не найден."));
        return;
    }

    BookingDialog dlg(*roomOpt, userEmail_, this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    const Date in = dlg.checkIn();
    const Date out = dlg.checkOut();

    const auto bookingId = hotel_.bookRoom(roomId, in, out, dlg.clientName().toStdString());
    if (!bookingId) {
        QMessageBox::warning(
            this, QStringLiteral("Бронирование"),
            QStringLiteral("Номер занят на выбранные даты или неверный период."));
        return;
    }

    QMessageBox::information(
        this, QStringLiteral("ROOMRUSH"),
        QStringLiteral("Бронь №%1 создана.\nИтого: %2 ₽")
            .arg(*bookingId)
            .arg(hotel_.calcCost(*roomOpt, in, out), 0, 'f', 2));

    refreshHome();
}
