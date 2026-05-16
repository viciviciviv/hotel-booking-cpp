#include "RoomCardWidget.h"

#include <QGraphicsDropShadowEffect>
#include <QLabel>
#include <QLinearGradient>
#include <QPainter>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

QPixmap roomCoverPixmap(int roomId, const QSize& size) {
    QPixmap px(size);
    px.fill(Qt::transparent);
    QPainter painter(&px);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor top;
    QColor bottom;
    switch (roomId % 3) {
    case 0:
        top = QColor(255, 183, 120);
        bottom = QColor(120, 90, 160);
        break;
    case 1:
        top = QColor(120, 200, 220);
        bottom = QColor(40, 80, 140);
        break;
    default:
        top = QColor(255, 210, 140);
        bottom = QColor(200, 100, 80);
        break;
    }

    QLinearGradient gradient(0, 0, size.width(), size.height());
    gradient.setColorAt(0.0, top);
    gradient.setColorAt(1.0, bottom);
    painter.fillRect(px.rect(), gradient);

    painter.setPen(QColor(255, 255, 255, 60));
    for (int i = 0; i < 5; ++i) {
        painter.drawEllipse(QPoint(size.width() - 40 - i * 18, 30 + i * 12), 50, 30);
    }
    painter.end();
    return px;
}

}  // namespace

RoomCardWidget::RoomCardWidget(const Room& room, QWidget* parent)
    : QWidget(parent)
    , roomId_(room.id) {
    setObjectName(QStringLiteral("RoomCard"));
    setStyleSheet(QStringLiteral(
        "QWidget#RoomCard { background: transparent; }"
        "QFrame#CardFrame {"
        "  background: #FFFFFF;"
        "  border-radius: 12px;"
        "}"
        "QLabel#CardTitle {"
        "  color: #FFFFFF;"
        "  font-size: 18px;"
        "  font-weight: 700;"
        "}"
        "QLabel#CardDesc {"
        "  color: #333333;"
        "  font-size: 13px;"
        "  padding: 12px 14px 4px 14px;"
        "}"
        "QPushButton#BookBtn {"
        "  background-color: #C8E6B0;"
        "  color: #1A1A1A;"
        "  border: none;"
        "  border-radius: 6px;"
        "  padding: 10px 24px;"
        "  font-size: 14px;"
        "  font-weight: 600;"
        "  margin: 8px 14px 14px 14px;"
        "}"
        "QPushButton#BookBtn:hover {"
        "  background-color: #B8DB9E;"
        "}"));

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 20);

    auto* frame = new QFrame(this);
    frame->setObjectName(QStringLiteral("CardFrame"));
    frame->setFrameShape(QFrame::NoFrame);

    auto* shadow = new QGraphicsDropShadowEffect(frame);
    shadow->setBlurRadius(18);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 45));
    frame->setGraphicsEffect(shadow);

    auto* cardLayout = new QVBoxLayout(frame);
    cardLayout->setContentsMargins(0, 0, 0, 0);
    cardLayout->setSpacing(0);

    const int imageH = 220;
    auto* imageLabel = new QLabel(frame);
    imageLabel->setFixedHeight(imageH);
    imageLabel->setPixmap(roomCoverPixmap(room.id, QSize(560, imageH)));
    imageLabel->setScaledContents(true);

    QString title = QString::fromStdString(room.description);
    if (room.type == "SUITE")
        title = QStringLiteral("Prestige Invest Croatia");
    auto* titleLabel = new QLabel(title, imageLabel);
    titleLabel->setObjectName(QStringLiteral("CardTitle"));
    titleLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    auto* titleWrap = new QVBoxLayout(imageLabel);
    titleWrap->setContentsMargins(14, 12, 14, 0);
    titleWrap->addWidget(titleLabel, 0, Qt::AlignLeft | Qt::AlignTop);

    const QString body = QStringLiteral(
        "Терраса с видом на море — уютная зона отдыха на открытом воздухе с панорамным "
        "видом на закат и морское побережье. Номер %1 · %2, от %3 ₽/сутки.")
        .arg(room.id)
        .arg(QString::fromStdString(room.type))
        .arg(room.price, 0, 'f', 0);

    auto* desc = new QLabel(body, frame);
    desc->setObjectName(QStringLiteral("CardDesc"));
    desc->setWordWrap(true);

    auto* bookBtn = new QPushButton(QStringLiteral("Забронировать"), frame);
    bookBtn->setObjectName(QStringLiteral("BookBtn"));
    bookBtn->setCursor(Qt::PointingHandCursor);

    cardLayout->addWidget(imageLabel);
    cardLayout->addWidget(desc);
    cardLayout->addWidget(bookBtn, 0, Qt::AlignHCenter);

    outer->addWidget(frame);

    connect(bookBtn, &QPushButton::clicked, this, [this]() { emit bookClicked(roomId_); });
}
