#pragma once

#include <QWidget>

class QLineEdit;

class LoginPage : public QWidget {
    Q_OBJECT

public:
    explicit LoginPage(QWidget* parent = nullptr);
    QString email() const;

signals:
    void loginSucceeded(const QString& email);

private:
    QLineEdit* emailEdit_{nullptr};
};
