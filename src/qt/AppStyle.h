#pragma once

#include <QString>

namespace AppStyle {

inline QString pink() { return QStringLiteral("#E9A8A8"); }
inline QString cardGreen() { return QStringLiteral("#C8E6B0"); }
inline QString cardGreenHover() { return QStringLiteral("#B8DB9E"); }

inline QString appStyleSheet() {
    return QStringLiteral(R"(
        QWidget#AppRoot, QMainWindow {
            background-color: #E9A8A8;
        }
        QScrollArea {
            background: transparent;
            border: none;
        }
        QScrollArea > QWidget > QWidget {
            background: transparent;
        }
        QLineEdit {
            background: #FFFFFF;
            border: 1px solid #E0E0E0;
            border-radius: 14px;
            padding: 10px 16px;
            font-size: 14px;
            color: #222222;
        }
        QLineEdit:focus {
            border: 1px solid #888888;
        }
    )");
}

inline QString loginStyleSheet() {
    return QStringLiteral(R"(
        QLabel#LoginTitle {
            font-size: 26px;
            font-weight: 700;
            color: #111111;
        }
        QLabel#LoginSubtitle {
            font-size: 14px;
            color: #222222;
        }
        QLabel#LoginLegal {
            font-size: 11px;
            color: #666666;
        }
        QLabel#RoomRushBrand {
            font-family: "Times New Roman", "Georgia", serif;
            font-size: 28px;
            font-weight: 400;
            letter-spacing: 8px;
            color: #111111;
        }
        QPushButton#BtnRegisterEmail {
            background-color: #111111;
            color: #FFFFFF;
            border: none;
            border-radius: 14px;
            padding: 12px;
            font-size: 14px;
            font-weight: 600;
        }
        QPushButton#BtnRegisterEmail:hover {
            background-color: #333333;
        }
        QPushButton#BtnGoogle {
            background-color: #E8E8E8;
            color: #111111;
            border: none;
            border-radius: 14px;
            padding: 12px;
            font-size: 14px;
        }
        QPushButton#BtnGoogle:hover {
            background-color: #DDDDDD;
        }
    )");
}

inline QString homeStyleSheet() {
    return QStringLiteral(R"(
        QLineEdit#SearchBar {
            min-height: 36px;
            padding-left: 36px;
            font-size: 14px;
        }
        QLabel#ProfileName {
            font-size: 11px;
            color: #222222;
        }
        QFrame#AdBox {
            background: #FFFFFF;
            border-radius: 8px;
            border: 1px solid #DDDDDD;
        }
        QLabel#AdTitle {
            font-size: 11px;
            font-weight: 600;
            color: #333333;
        }
        QPushButton#NavCircle {
            background: #FFFFFF;
            border: 2px solid #333333;
            border-radius: 28px;
            min-width: 56px;
            max-width: 56px;
            min-height: 56px;
            max-height: 56px;
            font-size: 22px;
        }
        QPushButton#NavCircle:hover {
            background: #FFF5F5;
        }
        QPushButton#NavCircle:checked {
            background: #FFFFFF;
            border-width: 3px;
        }
    )");
}

}  // namespace AppStyle
