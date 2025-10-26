#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <QPushButton>
#include <QScrollArea>
#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include <QString>

class TtsEngine;

// 带悬浮放大效果的图标按钮
class IconButton : public QPushButton {
    Q_OBJECT
    Q_PROPERTY(double scaleFactor READ scaleFactor WRITE setScaleFactor)
    
public:
    explicit IconButton(const QString& iconType, QWidget* parent = nullptr);
    
    double scaleFactor() const { return m_scale; }
    void setScaleFactor(double value);
    
protected:
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    
private:
    QString m_iconType;
    double m_scale;
};

// 可拖动的滚动区域
class DraggableScrollArea : public QScrollArea {
    Q_OBJECT
    
public:
    explicit DraggableScrollArea(QWidget* parent = nullptr);
    
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    
private:
    bool m_dragging;
    QPoint m_lastPos;
};

// 单个句子播放器组件
class SentencePlayer : public QFrame {
    Q_OBJECT
    
public:
    explicit SentencePlayer(const QString& sentence, TtsEngine* ttsEngine, QWidget* parent = nullptr);
    
private slots:
    void playSentence();
    
private:
    QString m_sentence;
    TtsEngine* m_ttsEngine;
    QPushButton* m_playBtn;
};

#endif // COMPONENTS_H

