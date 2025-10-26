#include "DictionaryApp.h"
#include "FloatingBall.h"
#include "FloatingMenu.h"
#include "SelectionOverlay.h"
#include "ResultWindow.h"
#include "SettingsDialog.h"
#include "TtsEngine.h"
#include "TextProcessor.h"
#include "OcrEngine.h"
#include "TranslationEngine.h"
#include "Config.h"
#include <QScreen>
#include <QApplication>
#include <QPixmap>
#include <QDebug>

DictionaryApp::DictionaryApp(QObject* parent)
    : QObject(parent)
    , m_textProcessor(new TextProcessor())
    , m_ttsEngine(new TtsEngine(this))
    , m_ocrEngine(new OcrEngine(this))
    , m_translationEngine(new TranslationEngine(this))
    , m_resultWindowEn(nullptr)
    , m_resultWindowZh(nullptr)
    , m_currentLanguage("en")
    , m_overlay(nullptr)
{
    // 检查OCR可用性
    OcrEngine::checkAvailability();
    
    // 初始化UI
    initUi();
    
    // 连接OCR引擎信号
    connect(m_ocrEngine, &OcrEngine::finished, this, &DictionaryApp::handleOcrResult);
    connect(m_ocrEngine, &OcrEngine::error, this, &DictionaryApp::handleOcrError);
    
    // 连接翻译引擎信号
    connect(m_translationEngine, &TranslationEngine::finished, this, &DictionaryApp::handleTranslationResult);
    connect(m_translationEngine, &TranslationEngine::correctionFinished, this, &DictionaryApp::handleCorrectionResult);
    connect(m_translationEngine, &TranslationEngine::error, this, &DictionaryApp::handleTranslationError);
}

DictionaryApp::~DictionaryApp() {
    delete m_textProcessor;
    
    if (m_resultWindowEn) {
        delete m_resultWindowEn;
    }
    
    if (m_resultWindowZh) {
        delete m_resultWindowZh;
    }
    
    if (m_overlay) {
        delete m_overlay;
    }
}

void DictionaryApp::initUi() {
    // 创建悬浮球
    m_floatingBall = new FloatingBall();
    
    // 连接悬浮球的菜单创建信号
    connect(m_floatingBall, &FloatingBall::menuCreated, this, [this](FloatingMenu* menu) {
        qDebug() << "菜单已创建，连接信号";
        connect(menu, &FloatingMenu::translateClicked, this, &DictionaryApp::showSelectionOverlay);
        connect(menu, &FloatingMenu::settingsClicked, this, &DictionaryApp::showSettingsDialog);
    });
    
    m_floatingBall->show();
}

void DictionaryApp::showSelectionOverlay() {
    qDebug() << "显示选择覆盖层";
    
    if (m_overlay) {
        delete m_overlay;
    }
    
    m_overlay = new SelectionOverlay();
    connect(m_overlay, &SelectionOverlay::selectionMade, this, &DictionaryApp::handleSelection);
    m_overlay->show();
}

void DictionaryApp::handleSelection(const QRect& rect) {
    qDebug() << "选择区域:" << rect;
    
    // 截取屏幕区域
    QScreen* screen = QApplication::primaryScreen();
    QPixmap pixmap = screen->grabWindow(0, rect.x(), rect.y(), rect.width(), rect.height());
    m_currentScreenshot = pixmap.toImage();
    
    // 关闭覆盖层
    if (m_overlay) {
        m_overlay->close();
        m_overlay->deleteLater();
        m_overlay = nullptr;
    }
    
    // 直接开始OCR，不再询问语言（自动识别）
    startOcrAutoDetect();
}

void DictionaryApp::startOcrAutoDetect() {
    if (m_currentScreenshot.isNull()) {
        qDebug() << "当前截图为空";
        return;
    }
    
    // 默认使用英文OCR（Windows OCR会自动识别中英文混合）
    m_currentLanguage = "en";
    
    // 创建或获取结果窗口（统一使用英文窗口）
    if (!m_resultWindowEn) {
        m_resultWindowEn = new ResultWindow("en", m_ttsEngine);
    }
    ResultWindow* resultWindow = m_resultWindowEn;
    
    // 清空旧内容
    resultWindow->updateStatus("正在识别中...");
    resultWindow->show();
    resultWindow->raise();
    
    // 开始OCR识别
    qDebug() << "开始OCR识别，语言:" << m_currentLanguage;
    m_ocrEngine->recognize(m_currentScreenshot, m_currentLanguage);
}

void DictionaryApp::handleOcrResult(const QString& text) {
    qDebug() << "OCR识别结果:" << text;
    
    ResultWindow* resultWindow = m_currentLanguage == "en" ? m_resultWindowEn : m_resultWindowZh;
    if (!resultWindow) {
        qDebug() << "结果窗口为空";
        return;
    }
    
    if (text.isEmpty() || text.startsWith("OCR识别错误") || text.startsWith("识别失败")) {
        QString errorMsg = text.isEmpty() ? "未识别到文本" : text;
        QString tips = "请尝试：\n1. 调整选区大小，确保包含完整文本\n2. 确保截图区域有清晰的文本\n3. 图像不要太小，建议至少100x100像素";
        resultWindow->setContent(errorMsg, tips);
        return;
    }
    
    if (text.trimmed().isEmpty()) {
        resultWindow->setContent("未识别到文本", 
                                "请尝试：\n1. 调整选区大小，确保包含完整文本\n2. 确保截图区域有清晰的文本\n3. 重新选择识别区域");
        return;
    }
    
    QString preprocessedText = TextProcessor::preprocessOcr(text);
    resultWindow->updateStatus(QString("识别中: %1").arg(preprocessedText));
    
    if (TextProcessor::needsCorrection(preprocessedText, m_currentLanguage)) {
        resultWindow->updateStatus("检测到识别异常，正在使用AI修正...");
        m_translationEngine->correct(preprocessedText, m_currentLanguage);
    } else {
        handleCorrectionResult(preprocessedText);
    }
}

void DictionaryApp::handleOcrError(const QString& errorMessage) {
    qDebug() << "OCR识别错误:" << errorMessage;
    
    ResultWindow* resultWindow = m_currentLanguage == "en" ? m_resultWindowEn : m_resultWindowZh;
    if (resultWindow) {
        resultWindow->setContent("识别失败", errorMessage);
    }
}

void DictionaryApp::handleCorrectionResult(const QString& correctedText) {
    qDebug() << "文本修正结果:" << correctedText;
    
    ResultWindow* resultWindow = m_currentLanguage == "en" ? m_resultWindowEn : m_resultWindowZh;
    if (!resultWindow) {
        return;
    }
    
    // 先设置OCR文本框的内容
    resultWindow->setOcrText(correctedText);
    resultWindow->updateStatus("正在获取详细解析和单词分析...");
    
    // 启动翻译（单词分析已包含在翻译API中）
    m_translationEngine->translate(correctedText, m_currentLanguage);
}

void DictionaryApp::handleTranslationResult(const QString& explanation) {
    qDebug() << "翻译结果长度:" << explanation.length();
    
    ResultWindow* resultWindow = m_currentLanguage == "en" ? m_resultWindowEn : m_resultWindowZh;
    if (!resultWindow) {
        return;
    }
    
    // 只更新翻译内容,不要重新设置OCR文本
    QString ocrText = resultWindow->getOcrText();
    resultWindow->setTranslationContent(explanation);
}

void DictionaryApp::handleTranslationError(const QString& errorMessage) {
    qDebug() << "翻译错误:" << errorMessage;
    
    ResultWindow* resultWindow = m_currentLanguage == "en" ? m_resultWindowEn : m_resultWindowZh;
    if (resultWindow) {
        resultWindow->setContent(resultWindow->getOcrText(), "翻译失败: " + errorMessage);
    }
}

void DictionaryApp::showSettingsDialog() {
    qDebug() << "显示设置对话框";
    
    SettingsDialog* dialog = new SettingsDialog();
    connect(dialog, &SettingsDialog::settingsChanged, this, &DictionaryApp::onSettingsChanged);
    dialog->exec();
    dialog->deleteLater();
}

void DictionaryApp::onSettingsChanged() {
    qDebug() << "设置已更改";
    
    // 重新加载配置
    Config::instance().loadUserConfig();
    qDebug() << "当前 OCR 引擎:" << Config::instance().ocrEngine();
    qDebug() << "当前 TTS 引擎:" << Config::instance().ttsEngine();
    
    if (Config::instance().ttsEngine() == "onnx") {
        qDebug() << "当前语音:" << Config::instance().ttsVoice();
    }
    
    // 重新检查OCR可用性
    OcrEngine::checkAvailability();
    
    // 重新加载 TTS 引擎
    m_ttsEngine->reloadEngine();
}

