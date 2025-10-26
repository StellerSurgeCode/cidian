#ifndef FLOATINGBALL_H
#define FLOATINGBALL_H

#include <QWidget>
#include <QPoint>
#include <QTimer>

class FloatingMenu;

class FloatingBall : public QWidget {
    Q_OBJECT
    
public:
    explicit FloatingBall(QWidget* parent = nullptr);
    
    FloatingMenu* menu() const { return m_menu; }
    
signals:
    void clicked();
    void menuCreated(FloatingMenu* menu);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    
private slots:
    void showMenuWithAnimation();
    void updateRotation();
    
private:
    void startRotationAnimation();
    
    QPoint m_offset;
    QPoint m_pressPos;
    bool m_isClick;
    int m_rotationAngle;
    FloatingMenu* m_menu;
    QTimer* m_rotationTimer;
    int m_rotationStep;
};

#endif // FLOATINGBALL_H

