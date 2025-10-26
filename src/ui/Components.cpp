#include "Components.h"
#include "Styles.h"
#include "TtsEngine.h"
#include <QPainter>
#include <QPropertyAnimation>
#include <QMouseEvent>
#include <QScrollBar>
#include <QFont>
#include <QHBoxLayout>
#include <QThread>
#include <QtMath>

// IconButton实现
IconButton::IconButton(const QString& iconType, QWidget* parent)
    : QPushButton(parent)
    , m_iconType(iconType)
    , m_scale(1.0)
{
    setFixedSize(48, 38);
    setStyleSheet(Styles::iconButton());
    setCursor(Qt::PointingHandCursor);
}

void IconButton::setScaleFactor(double value) {
    m_scale = value;
    update();
}

void IconButton::enterEvent(QEvent* event) {
    QPropertyAnimation* anim = new QPropertyAnimation(this, "scaleFactor");
    anim->setDuration(200);
    anim->setStartValue(1.0);
    anim->setEndValue(1.15);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    
    QPushButton::enterEvent(event);
}

void IconButton::leaveEvent(QEvent* event) {
    QPropertyAnimation* anim = new QPropertyAnimation(this, "scaleFactor");
    anim->setDuration(200);
    anim->setStartValue(m_scale);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    
    QPushButton::leaveEvent(event);
}

void IconButton::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    int centerX = 24;
    int centerY = 19;
    painter.translate(centerX, centerY);
    painter.scale(m_scale, m_scale);
    painter.translate(-centerX, -centerY);
    
    QPen pen(QColor(70, 90, 110), 2.5);
    painter.setPen(pen);
    
    if (m_iconType == "translate") {
        painter.drawEllipse(12, 7, 24, 24);
        painter.drawLine(24, 7, 24, 31);
        painter.drawArc(16, 11, 16, 8, 0, 180 * 16);
        painter.drawArc(16, 19, 16, 8, 0, -180 * 16);
    } else if (m_iconType == "settings") {
        // 齿轮图标
        painter.setBrush(Qt::NoBrush);
        painter.drawEllipse(14, 9, 20, 20);
        painter.drawEllipse(18, 13, 12, 12);
        
        for (int angle = 0; angle < 360; angle += 45) {
            double rad = qDegreesToRadians(static_cast<double>(angle));
            int x1 = centerX + static_cast<int>(10 * qCos(rad));
            int y1 = centerY + static_cast<int>(10 * qSin(rad));
            int x2 = centerX + static_cast<int>(13 * qCos(rad));
            int y2 = centerY + static_cast<int>(13 * qSin(rad));
            painter.drawLine(x1, y1, x2, y2);
        }
    }
}

// DraggableScrollArea实现
DraggableScrollArea::DraggableScrollArea(QWidget* parent)
    : QScrollArea(parent)
    , m_dragging(false)
{
    setCursor(Qt::OpenHandCursor);
}

void DraggableScrollArea::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_lastPos = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
    } else {
        QScrollArea::mousePressEvent(event);
    }
}

void DraggableScrollArea::mouseMoveEvent(QMouseEvent* event) {
    if (m_dragging) {
        QPoint delta = event->pos() - m_lastPos;
        m_lastPos = event->pos();
        
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        
        event->accept();
    } else {
        QScrollArea::mouseMoveEvent(event);
    }
}

void DraggableScrollArea::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        setCursor(Qt::OpenHandCursor);
        event->accept();
    } else {
        QScrollArea::mouseReleaseEvent(event);
    }
}

// SentencePlayer实现
SentencePlayer::SentencePlayer(const QString& sentence, TtsEngine* ttsEngine, QWidget* parent)
    : QFrame(parent)
    , m_sentence(sentence)
    , m_ttsEngine(ttsEngine)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(10, 8, 10, 8);
    
    QLabel* label = new QLabel(sentence);
    label->setWordWrap(true);
    QFont font("Microsoft YaHei UI", 13);
    label->setFont(font);
    label->setStyleSheet("color: #2c3e50; padding: 5px;");
    layout->addWidget(label, 1);
    
    m_playBtn = new QPushButton("播放");
    m_playBtn->setFixedSize(85, 38);
    QFont btnFont("Microsoft YaHei UI", 10, QFont::Bold);
    m_playBtn->setFont(btnFont);
    m_playBtn->setStyleSheet(R"(
        QPushButton {
            background-color: rgba(80, 180, 120, 180);
            color: white;
            border: 3px solid rgba(255, 255, 255, 200);
            border-radius: 8px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: rgba(70, 170, 110, 200);
            border: 3px solid rgba(255, 255, 255, 240);
        }
        QPushButton:pressed {
            background-color: rgba(60, 160, 100, 220);
        }
    )");
    connect(m_playBtn, &QPushButton::clicked, this, &SentencePlayer::playSentence);
    layout->addWidget(m_playBtn);
    
    setLayout(layout);
    setStyleSheet(R"(
        QFrame {
            background-color: rgba(236, 242, 248, 160);
            border-radius: 12px;
            border: 3px solid rgba(200, 215, 235, 120);
            margin: 4px 0;
        }
    )");
}

void SentencePlayer::playSentence() {
    QString text = m_sentence.split("|")[0].trimmed();
    m_playBtn->setText("⏸ 播放中");
    m_playBtn->setEnabled(false);
    
    QThread* thread = QThread::create([this, text]() {
        if (m_ttsEngine) {
            m_ttsEngine->playText(text);
        }
        QThread::msleep(500);
        QMetaObject::invokeMethod(this, [this]() {
            m_playBtn->setText("▶ 播放");
            m_playBtn->setEnabled(true);
        }, Qt::QueuedConnection);
    });
    
    thread->start();
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
}

