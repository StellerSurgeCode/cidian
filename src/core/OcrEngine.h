#ifndef OCRENGINE_H
#define OCRENGINE_H

#include <QObject>
#include <QThread>
#include <QImage>
#include <QString>

class OcrWorker : public QObject {
    Q_OBJECT
    
public:
    explicit OcrWorker(const QImage& image, const QString& language = "en");
    
public slots:
    void process();
    
signals:
    void finished(const QString& text);
    void error(const QString& errorMessage);
    
private:
    QString recognizeWithWindows();
    QString recognizeWithOnnx();
    QImage preprocessImage(const QImage& image);
    
    QImage m_image;
    QString m_language;
};

class OcrEngine : public QObject {
    Q_OBJECT
    
public:
    explicit OcrEngine(QObject* parent = nullptr);
    ~OcrEngine();
    
    // 开始OCR识别
    void recognize(const QImage& image, const QString& language = "en");
    
    // 检查OCR可用性
    static bool checkAvailability();
    
signals:
    void finished(const QString& text);
    void error(const QString& errorMessage);
    
private:
    QThread* m_workerThread;
};

#endif // OCRENGINE_H

