#include "HomePage.h"

#include "AppStyle.h"
#include "RoomCardWidget.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

namespace {

QWidget* makeAdBox(const QString& title, const QString& emoji, const QString& tint, QWidget* parent) {
    auto* box = new QFrame(parent);
    box->setObjectName(QStringLiteral("AdBox"));
    box->setFixedSize(130, 130);

    auto* layout = new QVBoxLayout(box);
    layout->setAlignment(Qt::AlignCenter);
    auto* icon = new QLabel(emoji, box);
    icon->setAlignment(Qt::AlignCenter);
    icon->setStyleSheet(QStringLiteral("font-size: 36px; background: transparent;"));
    auto* lbl = new QLabel(title, box);
    lbl->setObjectName(QStringLiteral("AdTitle"));
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setWordWrap(true);
    layout->addWidget(icon);
    layout->addWidget(lbl);
    box->setStyleSheet(QStringLiteral("QFrame#AdBox { background: %1; border-radius: 8px; }").arg(tint));
    return box;
}

QWidget* makeSidebar(QWidget* parent) {
    auto* col = new QVBoxLayout();
    col->setSpacing(16);
    col->addWidget(makeAdBox(
        QStringLiteral("NA KOA Coffee"), QStringLiteral("☕"),
        QStringLiteral("#D4C4A8"), parent));
    col->addWidget(makeAdBox(
        QStringLiteral("СУМКА женская"), QStringLiteral("👜"),
        QStringLiteral("#C8B8C8"), parent));
    col->addStretch();

    auto* wrap = new QWidget(parent);
    wrap->setFixedWidth(150);
    wrap->setLayout(col);
    return wrap;
}

}  // namespace

HomePage::HomePage(QWidget* parent)
    : QWidget(parent) {
    setObjectName(QStringLiteral("AppRoot"));
    setStyleSheet(AppStyle::appStyleSheet() + AppStyle::homeStyleSheet());

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(20, 16, 20, 12);
    root->setSpacing(12);

    auto* header = new QHBoxLayout();
    header->setSpacing(12);

    auto* searchWrap = new QWidget(this);
    auto* searchLayout = new QHBoxLayout(searchWrap);
    searchLayout->setContentsMargins(8, 0, 8, 0);
    search_ = new QLineEdit(searchWrap);
    search_->setObjectName(QStringLiteral("SearchBar"));
    search_->setPlaceholderText(QStringLiteral("Search..."));
    auto* searchIcon = new QLabel(QStringLiteral("🔍"), searchWrap);
    searchIcon->setFixedWidth(24);
    searchLayout->addWidget(searchIcon);
    searchLayout->addWidget(search_, 1);

    auto* profileCol = new QVBoxLayout();
    profileCol->setSpacing(2);
    auto* avatar = new QLabel(QStringLiteral("👤"), this);
    avatar->setAlignment(Qt::AlignCenter);
    avatar->setFixedSize(40, 40);
    avatar->setStyleSheet(QStringLiteral(
        "background: #FFFFFF; border-radius: 20px; border: 1px solid #333; font-size: 20px;"));
    profileLabel_ = new QLabel(QStringLiteral("guest"), this);
    profileLabel_->setObjectName(QStringLiteral("ProfileName"));
    profileLabel_->setAlignment(Qt::AlignCenter);
    profileCol->addWidget(avatar, 0, Qt::AlignHCenter);
    profileCol->addWidget(profileLabel_);

    header->addWidget(searchWrap, 1);
    header->addLayout(profileCol);
    root->addLayout(header);

    connect(search_, &QLineEdit::textChanged, this, &HomePage::applySearch);

    auto* body = new QHBoxLayout();
    body->setSpacing(16);

    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto* feedHost = new QWidget(scroll);
    feedLayout_ = new QVBoxLayout(feedHost);
    feedLayout_->setContentsMargins(0, 0, 8, 0);
    feedLayout_->setSpacing(0);
    scroll->setWidget(feedHost);
    scroll->setMinimumWidth(420);

    body->addWidget(makeSidebar(this));
    body->addWidget(scroll, 1);
    body->addWidget(makeSidebar(this));
    root->addLayout(body, 1);

    auto* navLine = new QFrame(this);
    navLine->setFrameShape(QFrame::HLine);
    navLine->setStyleSheet(QStringLiteral("color: #333333;"));

    auto* navRow = new QHBoxLayout();
    navRow->addStretch();
    auto* nav = new QHBoxLayout();
    nav->setSpacing(48);

    auto* btnHome = new QPushButton(QStringLiteral("🏠"), this);
    auto* btnTravel = new QPushButton(QStringLiteral("✈"), this);
    auto* btnPlay = new QPushButton(QStringLiteral("▶"), this);
    for (auto* b : {btnHome, btnTravel, btnPlay}) {
        b->setObjectName(QStringLiteral("NavCircle"));
        b->setCursor(Qt::PointingHandCursor);
        b->setCheckable(true);
        nav->addWidget(b);
    }
    btnHome->setChecked(true);

    navRow->addLayout(nav);
    navRow->addStretch();

    root->addWidget(navLine);
    root->addLayout(navRow);
}

void HomePage::setUserName(const QString& name) {
    userName_ = name;
    const QString display = name.contains(QLatin1Char('@'))
                                ? name.left(name.indexOf(QLatin1Char('@')))
                                : name;
    if (profileLabel_)
        profileLabel_->setText(display.isEmpty() ? QStringLiteral("guest") : display);
}

void HomePage::setRooms(const std::vector<Room>& rooms) {
    rooms_ = rooms;
    filtered_ = rooms;
    rebuildFeed();
}

void HomePage::setBookings(const std::vector<Booking>& bookings) {
    bookings_ = bookings;
}

void HomePage::applySearch(const QString& text) {
    filtered_.clear();
    const QString q = text.trimmed().toLower();
    if (q.isEmpty()) {
        filtered_ = rooms_;
    } else {
        for (const auto& r : rooms_) {
            const QString blob = QStringLiteral("%1 %2 %3 %4")
                                     .arg(r.id)
                                     .arg(QString::fromStdString(r.type))
                                     .arg(QString::fromStdString(r.description))
                                     .arg(r.price)
                                     .toLower();
            if (blob.contains(q))
                filtered_.push_back(r);
        }
    }
    rebuildFeed();
}

void HomePage::clearFeed() {
    QLayoutItem* item;
    while ((item = feedLayout_->takeAt(0)) != nullptr) {
        if (item->widget())
            item->widget()->deleteLater();
        delete item;
    }
}

void HomePage::rebuildFeed() {
    clearFeed();
    for (const auto& room : filtered_) {
        auto* card = new RoomCardWidget(room, this);
        connect(card, &RoomCardWidget::bookClicked, this, &HomePage::bookRoomRequested);
        feedLayout_->addWidget(card);
    }
    feedLayout_->addStretch();
}
