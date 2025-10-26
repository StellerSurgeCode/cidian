#ifndef SELECTIONOVERLAY_H
#define SELECTIONOVERLAY_H

#include <QWidget>
#include <QRect>
#include <QPoint>
#include <QPushButton>

class SelectionOverlay : public QWidget {
    Q_OBJECT
    
public:
    explicit SelectionOverlay(QWidget* parent = nullptr);
    
signals:
    void selectionMade(const QRect& rect);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    
private slots:
    void confirmSelection();
    void updateButtonPositions();
    
private:
    bool isNearPoint(const QPoint& pos, const QPoint& target, int threshold);
    
    QPoint m_startPos;
    QPoint m_endPos;
    bool m_isDrawing;
    QString m_resizeHandle;
    QPoint m_dragOffset;
    QPushButton* m_confirmBtn;
    QPushButton* m_cancelBtn;
};

#endif // SELECTIONOVERLAY_H

