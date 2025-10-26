#include "Config.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

Config& Config::instance() {
    static Config instance;
    return instance;
}

Config::Config()
    : m_apiKey("")
    , m_apiBaseUrl("https://api.deepseek.com/v1/chat/completions")
    , m_ttsRate(-2)
    , m_ttsVolume(100)
    , m_ocrMinSize(200)
    , m_ocrEngine("onnx")
    , m_ocrDebugMode(false)
    , m_ocrDebugDir("ocr_debug")
    , m_ttsEngine("edge")
    , m_ttsVoice("expr-voice-3-f")
    , m_ttsSpeed(0.85)
    , m_windowOpacity(1.0)
    , m_animationDuration(300)
    , m_menuExpandDuration(350)
{
    // 获取可写路径
    QString appDir = QCoreApplication::applicationDirPath();
    m_configFile = appDir + "/user_config.json";
    
    // 启动时加载配置
    loadUserConfig();
}

void Config::loadUserConfig() {
    QFile file(m_configFile);
    if (!file.exists()) {
        qDebug() << "配置文件不存在，使用默认配置";
        return;
    }
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开配置文件:" << m_configFile;
        return;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        qDebug() << "配置文件格式错误";
        return;
    }
    
    QJsonObject obj = doc.object();
    
    if (obj.contains("ocr_engine")) {
        m_ocrEngine = obj["ocr_engine"].toString();
    }
    
    if (obj.contains("tts_engine")) {
        m_ttsEngine = obj["tts_engine"].toString();
    }
    
    if (obj.contains("tts_voice")) {
        m_ttsVoice = obj["tts_voice"].toString();
    }
    
    qDebug() << "配置加载成功";
    qDebug() << "OCR引擎:" << m_ocrEngine;
    qDebug() << "TTS引擎:" << m_ttsEngine;
    qDebug() << "TTS语音:" << m_ttsVoice;
}

void Config::saveUserConfig() {
    QJsonObject obj;
    obj["ocr_engine"] = m_ocrEngine;
    obj["tts_engine"] = m_ttsEngine;
    obj["tts_voice"] = m_ttsVoice;
    
    QJsonDocument doc(obj);
    
    QFile file(m_configFile);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "无法保存配置文件:" << m_configFile;
        return;
    }
    
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    
    qDebug() << "配置保存成功:" << m_configFile;
}

void Config::setOcrEngine(const QString& engine) {
    m_ocrEngine = engine;
}

void Config::setTtsEngine(const QString& engine) {
    m_ttsEngine = engine;
}

void Config::setTtsVoice(const QString& voice) {
    m_ttsVoice = voice;
}

