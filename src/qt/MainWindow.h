#pragma once

#include <QMainWindow>

#include "Hotel.h"

class HomePage;
class LoginPage;
class QStackedWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onLogin(const QString& email);
    void onBookRoom(int roomId);
    void refreshHome();

private:
    void loadData();

    Hotel hotel_;
    QString userEmail_;

    QStackedWidget* stack_{nullptr};
    LoginPage* login_{nullptr};
    HomePage* home_{nullptr};
};
