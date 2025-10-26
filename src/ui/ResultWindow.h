#ifndef RESULTWINDOW_H
#define RESULTWINDOW_H

#include <QWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QMap>
#include <QVariantMap>

class TtsEngine;

class ResultWindow : public QWidget {
    Q_OBJECT
    
public:
    explicit ResultWindow(const QString& language, TtsEngine* ttsEngine, QWidget* parent = nullptr);
    
    void setContent(const QString& ocrResult, const QString& explanation);
    void setTranslationContent(const QString& explanation);
    void updateStatus(const QString& statusText);
    QString getOcrText() const;
    void setOcrText(const QString& text);
    
protected:
    void closeEvent(QCloseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void showEvent(QShowEvent* event) override;
    
private slots:
    void playOriginal();
    void playTranslation(const QString& text);
    
private:
    void parseAndDisplay(const QString& text);
    QVariantMap extractWordData(const QString& text);
    QString highlightText(const QString& text);
    void setWordData(const QVariantMap& wordData);
    void showWordDetailInline(const QString& word, const QVariantMap& wordData);
    void addEnglishContentInline(const QVariantMap& data, QVBoxLayout* layout);
    void expandWindowForDetails();
    
    QString m_language;
    TtsEngine* m_ttsEngine;
    QString m_currentExplanation;
    QVariantMap m_wordData;
    
    QFrame* m_header;
    QTextEdit* m_ocrText;
    QPushButton* m_playOriginalBtn;
    QVBoxLayout* m_contentLayout;
    QWidget* m_contentWidget;
    QLabel* m_statusLabel;
    
    QFrame* m_currentWordDetailFrame;
    QVBoxLayout* m_currentWordDetailLayout;
    
    bool m_dragging;
    QPoint m_dragPosition;
};

#endif // RESULTWINDOW_H

