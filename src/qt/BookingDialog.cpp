#include "BookingDialog.h"

#include "common.h"

#include <QDateEdit>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QFormLayout>
#include <QLabel>
#include <QLocale>
#include <QLineEdit>
#include <QMessageBox>
#include <QVBoxLayout>

namespace {

Date fromQDate(const QDate& q) {
    return {q.year(), q.month(), q.day()};
}

QDateEdit* makeDateEdit(QWidget* parent) {
    auto* edit = new QDateEdit(QDate::currentDate(), parent);
    edit->setLocale(QLocale(QLocale::Russian, QLocale::Russia));
    edit->setCalendarPopup(true);
    edit->setDisplayFormat(QStringLiteral("dd.MM.yyyy"));
    return edit;
}

}  // namespace

BookingDialog::BookingDialog(const Room& room, const QString& clientDefault, QWidget* parent)
    : QDialog(parent)
    , room_(room) {
    setWindowTitle(QStringLiteral("Бронирование — номер %1").arg(room.id));
    setMinimumWidth(360);
    setStyleSheet(QStringLiteral(
        "QDialog { background: #FFFFFF; }"
        "QPushButton { padding: 8px 16px; }"));

    auto* layout = new QVBoxLayout(this);
    auto* header = new QLabel(
        QStringLiteral("Номер %1 · %2\nот %3 ₽/сутки")
            .arg(room.id)
            .arg(QString::fromStdString(room.type))
            .arg(room.price, 0, 'f', 0),
        this);
    header->setWordWrap(true);

    auto* form = new QFormLayout();
    checkIn_ = makeDateEdit(this);
    checkOut_ = makeDateEdit(this);
    checkOut_->setDate(checkIn_->date().addDays(1));
    client_ = new QLineEdit(clientDefault, this);

    form->addRow(QStringLiteral("Заезд:"), checkIn_);
    form->addRow(QStringLiteral("Выезд:"), checkOut_);
    form->addRow(QStringLiteral("Клиент:"), client_);

    totalLabel_ = new QLabel(this);

    auto updateTotal = [this]() {
        const Date in = fromQDate(checkIn_->date());
        const Date out = fromQDate(checkOut_->date());
        const double cost = calcCost(room_, in, out);  // common.h
        totalLabel_->setText(QStringLiteral("Итого: %1 ₽").arg(cost, 0, 'f', 2));
    };
    connect(checkIn_, &QDateEdit::dateChanged, this, updateTotal);
    connect(checkOut_, &QDateEdit::dateChanged, this, updateTotal);
    updateTotal();

    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Забронировать"));
    buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));

    layout->addWidget(header);
    layout->addLayout(form);
    layout->addWidget(totalLabel_);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, [this]() {
        const Date in = fromQDate(checkIn_->date());
        const Date out = fromQDate(checkOut_->date());
        if (!in.isValid() || !out.isValid() || !(in < out)) {
            QMessageBox::warning(this, QStringLiteral("Даты"), QStringLiteral("Некорректный период."));
            return;
        }
        if (client_->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("Клиент"), QStringLiteral("Введите имя."));
            return;
        }
        accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

Date BookingDialog::checkIn() const {
    return fromQDate(checkIn_->date());
}

Date BookingDialog::checkOut() const {
    return fromQDate(checkOut_->date());
}

QString BookingDialog::clientName() const {
    return client_->text().trimmed();
}

double BookingDialog::totalCost() const {
    return calcCost(room_, checkIn(), checkOut());
}
