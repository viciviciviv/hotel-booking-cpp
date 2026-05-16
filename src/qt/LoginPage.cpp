#include "LoginPage.h"

#include "AppStyle.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

QFrame* makeSeparator(QWidget* parent) {
    auto* row = new QFrame(parent);
    auto* layout = new QHBoxLayout(row);
    layout->setContentsMargins(0, 8, 0, 8);

    auto* lineL = new QFrame(row);
    lineL->setFrameShape(QFrame::HLine);
    lineL->setStyleSheet(QStringLiteral("color: #CCCCCC;"));

    auto* label = new QLabel(QStringLiteral("Войти с помощью"), row);
    label->setStyleSheet(QStringLiteral("color: #888888; font-size: 12px;"));

    auto* lineR = new QFrame(row);
    lineR->setFrameShape(QFrame::HLine);
    lineR->setStyleSheet(QStringLiteral("color: #CCCCCC;"));

    layout->addWidget(lineL, 1);
    layout->addWidget(label);
    layout->addWidget(lineR, 1);
    return row;
}

}  // namespace

LoginPage::LoginPage(QWidget* parent)
    : QWidget(parent) {
    setObjectName(QStringLiteral("AppRoot"));
    setStyleSheet(AppStyle::appStyleSheet() + AppStyle::loginStyleSheet());

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 32, 24, 24);
    root->addStretch(2);

    auto* center = new QWidget(this);
    center->setMaximumWidth(420);
    auto* form = new QVBoxLayout(center);
    form->setSpacing(14);

    auto* title = new QLabel(QStringLiteral("Создайте аккаунт"), center);
    title->setObjectName(QStringLiteral("LoginTitle"));
    title->setAlignment(Qt::AlignCenter);

    auto* subtitle = new QLabel(
        QStringLiteral("Введите email для удобного бронирования отелей"), center);
    subtitle->setObjectName(QStringLiteral("LoginSubtitle"));
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setWordWrap(true);

    emailEdit_ = new QLineEdit(center);
    emailEdit_->setPlaceholderText(QStringLiteral("email@domain.com"));
    emailEdit_->setAlignment(Qt::AlignCenter);

    auto* btnEmail = new QPushButton(QStringLiteral("Зарегистрируйтесь через email"), center);
    btnEmail->setObjectName(QStringLiteral("BtnRegisterEmail"));
    btnEmail->setCursor(Qt::PointingHandCursor);

    auto* btnGoogle = new QPushButton(QStringLiteral("  G     Google"), center);
    btnGoogle->setObjectName(QStringLiteral("BtnGoogle"));
    btnGoogle->setCursor(Qt::PointingHandCursor);

    auto* legal = new QLabel(
        QStringLiteral(
            "Нажимая «Продолжить», вы соглашаетесь с нашими "
            "Условиями использования и Политикой конфиденциальности"),
        center);
    legal->setObjectName(QStringLiteral("LoginLegal"));
    legal->setAlignment(Qt::AlignCenter);
    legal->setWordWrap(true);

    form->addWidget(title);
    form->addWidget(subtitle);
    form->addWidget(emailEdit_);
    form->addWidget(btnEmail);
    form->addWidget(makeSeparator(center));
    form->addWidget(btnGoogle);
    form->addWidget(legal);

    auto* centerRow = new QHBoxLayout();
    centerRow->addStretch();
    centerRow->addWidget(center, 0, Qt::AlignCenter);
    centerRow->addStretch();
    root->addLayout(centerRow);

    root->addStretch(2);

    auto* brand = new QLabel(QStringLiteral("ROOMRUSH"), this);
    brand->setObjectName(QStringLiteral("RoomRushBrand"));
    brand->setAlignment(Qt::AlignCenter);
    root->addWidget(brand);

    auto submit = [this]() {
        const QString email = emailEdit_->text().trimmed();
        if (email.isEmpty() || !email.contains(QLatin1Char('@'))) {
            emailEdit_->setFocus();
            return;
        }
        emit loginSucceeded(email);
    };
    connect(btnEmail, &QPushButton::clicked, this, submit);
    connect(btnGoogle, &QPushButton::clicked, this, submit);
    connect(emailEdit_, &QLineEdit::returnPressed, this, submit);
}

QString LoginPage::email() const {
    return emailEdit_->text().trimmed();
}
