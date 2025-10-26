#ifndef DICTIONARYAPP_H
#define DICTIONARYAPP_H

#include <QObject>
#include <QImage>
#include <QRect>
#include <QString>
#include <QMap>
#include <QVariantMap>

class FloatingBall;
class FloatingMenu;
class SelectionOverlay;
class ResultWindow;
class SettingsDialog;
class TtsEngine;
class TextProcessor;
class OcrEngine;
class TranslationEngine;

class DictionaryApp : public QObject {
    Q_OBJECT
    
public:
    explicit DictionaryApp(QObject* parent = nullptr);
    ~DictionaryApp();
    
private slots:
    void showSelectionOverlay();
    void handleSelection(const QRect& rect);
    void handleOcrResult(const QString& text);
    void handleCorrectionResult(const QString& correctedText);
    void handleTranslationResult(const QString& explanation);
    void handleOcrError(const QString& errorMessage);
    void handleTranslationError(const QString& errorMessage);
    void showSettingsDialog();
    void onSettingsChanged();
    
private:
    void startOcrAutoDetect();
    void initUi();
    
    TextProcessor* m_textProcessor;
    TtsEngine* m_ttsEngine;
    OcrEngine* m_ocrEngine;
    TranslationEngine* m_translationEngine;
    
    ResultWindow* m_resultWindowEn;
    ResultWindow* m_resultWindowZh;
    
    QString m_currentLanguage;
    QImage m_currentScreenshot;
    QMap<QString, QVariantMap> m_wordDataCache;
    
    FloatingBall* m_floatingBall;
    SelectionOverlay* m_overlay;
};

#endif // DICTIONARYAPP_H

