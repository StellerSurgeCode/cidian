#include "SelectionOverlay.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QScreen>
#include <QApplication>
#include <QFont>

SelectionOverlay::SelectionOverlay(QWidget* parent)
    : QWidget(parent)
    , m_isDrawing(true)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    showFullScreen();
    setCursor(Qt::CrossCursor);
    
    m_confirmBtn = new QPushButton("✓ 确认识别", this);
    m_confirmBtn->setMinimumSize(130, 45);
    QFont font("Microsoft YaHei UI", 13, QFont::Bold);
    m_confirmBtn->setFont(font);
    m_confirmBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #34C759;
            color: white;
            border: none;
            border-radius: 12px;
            padding: 10px 20px;
        }
        QPushButton:hover {
            background-color: #30B350;
        }
        QPushButton:pressed {
            background-color: #2CA047;
        }
    )");
    connect(m_confirmBtn, &QPushButton::clicked, this, &SelectionOverlay::confirmSelection);
    m_confirmBtn->hide();
    
    m_cancelBtn = new QPushButton("✕ 取消", this);
    m_cancelBtn->setMinimumSize(130, 45);
    m_cancelBtn->setFont(font);
    m_cancelBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #FF3B30;
            color: white;
            border: none;
            border-radius: 12px;
            padding: 10px 20px;
        }
        QPushButton:hover {
            background-color: #E6352A;
        }
        QPushButton:pressed {
            background-color: #CC2E24;
        }
    )");
    connect(m_cancelBtn, &QPushButton::clicked, this, &QWidget::close);
    m_cancelBtn->hide();
}

void SelectionOverlay::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    painter.fillRect(rect(), QColor(0, 0, 0, 80));
    
    if (!m_startPos.isNull() && !m_endPos.isNull()) {
        QRect selRect = QRect(m_startPos, m_endPos).normalized();
        
        painter.setCompositionMode(QPainter::CompositionMode_Clear);
        painter.fillRect(selRect, QColor(0, 0, 0, 0));
        painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
        
        painter.setPen(QPen(QColor("#007AFF"), 3, Qt::SolidLine));
        painter.drawRect(selRect);
        
        if (!m_isDrawing) {
            int handleSize = 12;
            painter.setBrush(QColor("white"));
            painter.setPen(QPen(QColor("#007AFF"), 2));
            
            QList<QPoint> handles;
            handles << selRect.topLeft() << selRect.topRight() 
                    << selRect.bottomLeft() << selRect.bottomRight();
            
            for (const QPoint& pt : handles) {
                painter.drawEllipse(pt, handleSize/2, handleSize/2);
            }
        }
        
        QString sizeText = QString("%1 x %2").arg(selRect.width()).arg(selRect.height());
        painter.setPen(QColor(255, 255, 255));
        QFont font("Microsoft YaHei UI", 11, QFont::Bold);
        painter.setFont(font);
        painter.drawText(selRect.bottomRight() + QPoint(10, 20), sizeText);
        
        QString tipText = m_isDrawing ? "松开鼠标完成框选" : "拖动角点调整大小 | 拖动选区内部移动位置";
        QFont tipFont("Microsoft YaHei UI", 13, QFont::Bold);
        painter.setFont(tipFont);
        QRect textRect = painter.boundingRect(rect(), Qt::AlignTop | Qt::AlignHCenter, tipText);
        
        QRect bgRect = textRect.adjusted(-20, -12, 20, 12);
        bgRect.moveTop(20);
        
        painter.setBrush(QColor(255, 255, 255, 230));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(bgRect, 12, 12);
        
        painter.setPen(QColor("#000000"));
        painter.drawText(bgRect, Qt::AlignCenter, tipText);
    }
}

void SelectionOverlay::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (m_isDrawing) {
            m_startPos = event->pos();
            m_endPos = event->pos();
        } else {
            QRect selRect = QRect(m_startPos, m_endPos).normalized();
            int handleSize = 12;
            QPoint pos = event->pos();
            
            if (isNearPoint(pos, selRect.topLeft(), handleSize)) {
                m_resizeHandle = "tl";
                setCursor(Qt::SizeFDiagCursor);
            } else if (isNearPoint(pos, selRect.topRight(), handleSize)) {
                m_resizeHandle = "tr";
                setCursor(Qt::SizeBDiagCursor);
            } else if (isNearPoint(pos, selRect.bottomLeft(), handleSize)) {
                m_resizeHandle = "bl";
                setCursor(Qt::SizeBDiagCursor);
            } else if (isNearPoint(pos, selRect.bottomRight(), handleSize)) {
                m_resizeHandle = "br";
                setCursor(Qt::SizeFDiagCursor);
            } else if (selRect.contains(pos)) {
                m_resizeHandle = "move";
                m_dragOffset = pos - selRect.topLeft();
                setCursor(Qt::SizeAllCursor);
            }
        }
    }
}

void SelectionOverlay::mouseMoveEvent(QMouseEvent* event) {
    if (m_isDrawing && !m_startPos.isNull()) {
        m_endPos = event->pos();
        update();
    } else if (!m_resizeHandle.isEmpty()) {
        QRect selRect = QRect(m_startPos, m_endPos).normalized();
        QPoint pos = event->pos();
        
        if (m_resizeHandle == "tl") {
            m_startPos = pos;
        } else if (m_resizeHandle == "tr") {
            m_endPos.setX(pos.x());
            m_startPos.setY(pos.y());
        } else if (m_resizeHandle == "bl") {
            m_endPos.setY(pos.y());
            m_startPos.setX(pos.x());
        } else if (m_resizeHandle == "br") {
            m_endPos = pos;
        } else if (m_resizeHandle == "move") {
            QPoint newTopLeft = pos - m_dragOffset;
            QPoint offset = newTopLeft - selRect.topLeft();
            m_startPos += offset;
            m_endPos += offset;
        }
        
        update();
    }
}

void SelectionOverlay::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (m_isDrawing && !m_startPos.isNull()) {
            QRect selRect = QRect(m_startPos, m_endPos).normalized();
            if (selRect.width() > 10 && selRect.height() > 10) {
                m_isDrawing = false;
                setCursor(Qt::ArrowCursor);
                updateButtonPositions();
                update();
            }
        } else {
            m_resizeHandle.clear();
            m_dragOffset = QPoint();
            setCursor(Qt::ArrowCursor);
            updateButtonPositions();
        }
    }
}

void SelectionOverlay::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        close();
    } else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space) {
        if (!m_isDrawing && !m_startPos.isNull() && !m_endPos.isNull()) {
            confirmSelection();
        }
    }
}

void SelectionOverlay::confirmSelection() {
    if (!m_isDrawing && !m_startPos.isNull() && !m_endPos.isNull()) {
        QRect selRect = QRect(m_startPos, m_endPos).normalized();
        if (selRect.width() > 10 && selRect.height() > 10) {
            emit selectionMade(selRect);
            close();
        }
    }
}

void SelectionOverlay::updateButtonPositions() {
    if (m_startPos.isNull() || m_endPos.isNull() || m_isDrawing) {
        m_confirmBtn->hide();
        m_cancelBtn->hide();
        return;
    }
    
    QRect selRect = QRect(m_startPos, m_endPos).normalized();
    int btnWidth = 140;
    int btnHeight = 48;
    int spacing = 15;
    int margin = 25;
    
    int confirmX = selRect.center().x() - btnWidth - spacing/2;
    int confirmY = selRect.bottom() + margin;
    
    if (confirmY + btnHeight > height()) {
        confirmY = selRect.top() - btnHeight - margin;
    }
    
    m_confirmBtn->setGeometry(confirmX, confirmY, btnWidth, btnHeight);
    m_cancelBtn->setGeometry(confirmX + btnWidth + spacing, confirmY, btnWidth, btnHeight);
    
    m_confirmBtn->show();
    m_cancelBtn->show();
}

bool SelectionOverlay::isNearPoint(const QPoint& pos, const QPoint& target, int threshold) {
    return (qAbs(pos.x() - target.x()) <= threshold && 
            qAbs(pos.y() - target.y()) <= threshold);
}

