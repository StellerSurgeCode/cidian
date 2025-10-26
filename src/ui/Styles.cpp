#include "Styles.h"

QString Styles::glassContainer() {
    return R"(
QWidget {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(250, 252, 255, 250),
        stop:1 rgba(240, 245, 252, 245));
    border-radius: 28px;
    border: 1.5px solid rgba(255, 255, 255, 220);
}
)";
}

QString Styles::menuContainer() {
    return R"(
QFrame {
    background-color: rgba(240, 244, 248, 230);
    border-radius: 18px;
    border: 1px solid rgba(255, 255, 255, 180);
}
)";
}

QString Styles::iconButton() {
    return R"(
QPushButton {
    background-color: transparent;
    border: none;
}
)";
}

QString Styles::spinBox() {
    return R"(
QSpinBox {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(250, 252, 255, 180),
        stop:1 rgba(245, 248, 252, 175));
    color: #4a5c6d;
    border: 1px solid rgba(220, 230, 240, 150);
    border-radius: 14px;
    padding: 10px;
    font-size: 20px;
    font-weight: 600;
}
QSpinBox::up-button, QSpinBox::down-button {
    width: 0px;
    border: none;
}
)";
}

QString Styles::buttonGreen() {
    return R"(
QPushButton {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(100, 210, 140, 230),
        stop:1 rgba(80, 190, 120, 225));
    color: white;
    border: 1px solid rgba(255, 255, 255, 150);
    border-radius: 14px;
    padding: 10px 20px;
    font-weight: 600;
}
QPushButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(90, 200, 130, 240),
        stop:1 rgba(70, 180, 110, 235));
}
QPushButton:pressed {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(80, 190, 120, 250),
        stop:1 rgba(60, 170, 100, 245));
}
QPushButton:disabled {
    background-color: rgba(230, 235, 240, 180);
    color: #a0b0c0;
}
)";
}

QString Styles::buttonOrange() {
    return R"(
QPushButton {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(255, 180, 80, 230),
        stop:1 rgba(245, 160, 60, 225));
    color: white;
    border: 1px solid rgba(255, 255, 255, 150);
    border-radius: 14px;
    padding: 10px 20px;
    font-weight: 600;
}
QPushButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(245, 170, 70, 240),
        stop:1 rgba(235, 150, 50, 235));
}
QPushButton:pressed {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(235, 160, 60, 250),
        stop:1 rgba(225, 140, 40, 245));
}
QPushButton:disabled {
    background-color: rgba(230, 235, 240, 180);
    color: #a0b0c0;
}
)";
}

QString Styles::buttonRed() {
    return R"(
QPushButton {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(255, 110, 100, 230),
        stop:1 rgba(245, 90, 80, 225));
    color: white;
    border: 1px solid rgba(255, 255, 255, 150);
    border-radius: 14px;
    padding: 10px 20px;
    font-weight: 600;
}
QPushButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(245, 100, 90, 240),
        stop:1 rgba(235, 80, 70, 235));
}
QPushButton:pressed {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 rgba(235, 90, 80, 250),
        stop:1 rgba(225, 70, 60, 245));
}
)";
}

