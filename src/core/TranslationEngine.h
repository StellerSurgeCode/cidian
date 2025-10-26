#ifndef TRANSLATIONENGINE_H
#define TRANSLATIONENGINE_H

#include <QObject>
#include <QThread>
#include <QString>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class TranslationWorker : public QObject {
    Q_OBJECT
    
public:
    explicit TranslationWorker(const QString& text, const QString& language = "en", bool isCorrection = false);
    
public slots:
    void process();
    
signals:
    void finished(const QString& result);
    void error(const QString& errorMessage);
    
private slots:
    void handleNetworkReply(QNetworkReply* reply);
    
private:
    QString m_text;
    QString m_language;
    bool m_isCorrection;
    QNetworkAccessManager* m_networkManager;
};

class TranslationEngine : public QObject {
    Q_OBJECT
    
public:
    explicit TranslationEngine(QObject* parent = nullptr);
    ~TranslationEngine();
    
    // 翻译文本
    void translate(const QString& text, const QString& language = "en");
    
    // 修正文本
    void correct(const QString& text, const QString& language = "en");
    
signals:
    void finished(const QString& result);
    void correctionFinished(const QString& result);
    void error(const QString& errorMessage);
    
private:
    QThread* m_workerThread;
};

#endif // TRANSLATIONENGINE_H

