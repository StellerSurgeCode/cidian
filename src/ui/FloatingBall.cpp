#include "FloatingBall.h"
#include "FloatingMenu.h"
#include <QPainter>
#include <QRadialGradient>
#include <QMouseEvent>
#include <QApplication>
#include <QScreen>

FloatingBall::FloatingBall(QWidget* parent)
    : QWidget(parent)
    , m_isClick(true)
    , m_rotationAngle(0)
    , m_menu(nullptr)
    , m_rotationTimer(nullptr)
    , m_rotationStep(0)
{
    setAttribute(Qt::WA_QuitOnClose, false);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(70, 70);
    
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    move(screenGeometry.width() - 100, screenGeometry.height() / 2);
}

void FloatingBall::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    
    int centerX = 35;
    int centerY = 35;
    int radius = 28;
    
    painter.save();
    
    if (m_rotationStep > 0) {
        painter.translate(centerX, centerY);
        painter.rotate(m_rotationStep);
        painter.translate(-centerX, -centerY);
    }
    
    // 外层发光
    for (int i = 0; i < 10; i++) {
        int alpha = 35 - i * 3;
        double offset = i * 0.6;
        QRadialGradient glowGradient(centerX, centerY, radius + offset);
        glowGradient.setColorAt(0, QColor(100, 150, 255, alpha));
        glowGradient.setColorAt(1, QColor(100, 150, 255, 0));
        painter.setBrush(glowGradient);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QPointF(centerX, centerY), radius + offset, radius + offset);
    }
    
    // 主体
    QRadialGradient mainGradient(centerX, centerY - 8, radius * 1.5);
    mainGradient.setColorAt(0, QColor(255, 255, 255, 250));
    mainGradient.setColorAt(0.5, QColor(245, 248, 252, 245));
    mainGradient.setColorAt(1, QColor(230, 240, 250, 240));
    painter.setBrush(mainGradient);
    painter.setPen(QPen(QColor(255, 255, 255, 200), 2));
    painter.drawEllipse(QPointF(centerX, centerY), radius, radius);
    
    // 内边框
    painter.setPen(QPen(QColor(200, 215, 235, 120), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(QPointF(centerX, centerY), radius - 1, radius - 1);
    
    // 高光
    QRadialGradient highlight(centerX, centerY - 10, radius * 0.8);
    highlight.setColorAt(0, QColor(255, 255, 255, 150));
    highlight.setColorAt(0.6, QColor(255, 255, 255, 60));
    highlight.setColorAt(1, QColor(255, 255, 255, 0));
    painter.setBrush(highlight);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(QPointF(centerX, centerY - 10), 18, 12);
    
    painter.restore();
    
    // 文字
    painter.setPen(QColor(40, 60, 90));
    QFont font("Microsoft YaHei UI", 12, QFont::Bold);
    painter.setFont(font);
    painter.drawText(rect(), Qt::AlignCenter, "辞典");
}

void FloatingBall::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_offset = event->pos();
        m_pressPos = event->globalPos();
        m_isClick = true;
        
        if (m_menu && m_menu->isExpanded()) {
            m_menu->collapse();
        }
    }
}

void FloatingBall::mouseMoveEvent(QMouseEvent* event) {
    if (event->buttons() & Qt::LeftButton) {
        if ((event->globalPos() - m_pressPos).manhattanLength() > 10) {
            m_isClick = false;
            move(mapToGlobal(event->pos() - m_offset));
            
            if (m_menu) {
                QRect ballRect = geometry();
                int menuX = ballRect.x() + 5;
                int menuY = ballRect.y() + ballRect.height() + 5;
                m_menu->move(menuX, menuY);
            }
        }
    }
}

void FloatingBall::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (m_isClick) {
            showMenuWithAnimation();
        }
        m_isClick = false;
    }
}

void FloatingBall::showMenuWithAnimation() {
    if (!m_menu) {
        m_menu = new FloatingMenu();
        // 发射菜单创建信号
        emit menuCreated(m_menu);
    }
    
    if (m_menu->isExpanded()) {
        m_menu->collapse();
        return;
    }
    
    QRect ballRect = geometry();
    int menuX = ballRect.x() + 5;
    int menuY = ballRect.y() + ballRect.height() + 5;
    
    m_menu->move(menuX, menuY);
    startRotationAnimation();
}

void FloatingBall::startRotationAnimation() {
    m_rotationStep = 0;
    
    if (m_rotationTimer) {
        if (m_rotationTimer->isActive()) {
            m_rotationTimer->stop();
        }
    } else {
        m_rotationTimer = new QTimer(this);
        connect(m_rotationTimer, &QTimer::timeout, this, &FloatingBall::updateRotation);
    }
    
    m_rotationTimer->start(16);
    
    if (m_menu) {
        m_menu->expand();
    }
}

void FloatingBall::updateRotation() {
    m_rotationStep += 24;
    if (m_rotationStep >= 360) {
        m_rotationTimer->stop();
        m_rotationStep = 0;
    }
    update();
}

