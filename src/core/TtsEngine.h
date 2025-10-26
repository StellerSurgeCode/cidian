#ifndef TTSENGINE_H
#define TTSENGINE_H

#include <QObject>
#include <QString>

class TtsEngine : public QObject {
    Q_OBJECT
    
public:
    explicit TtsEngine(QObject* parent = nullptr);
    ~TtsEngine();
    
    // 播放文本
    void playText(const QString& text, const QString& language = "en");
    
    // 重新加载引擎
    void reloadEngine();
    
private:
    void playWithEdgeTts(const QString& text, const QString& language);
    void playWithSapi(const QString& text, const QString& language);
    void playWithOnnx(const QString& text, const QString& language);
    
    QString m_engineType;
};

#endif // TTSENGINE_H

