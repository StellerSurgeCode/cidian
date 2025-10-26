#ifndef CONFIG_H
#define CONFIG_H

#include <QString>
#include <QSettings>
#include <QCoreApplication>
#include <QDir>

class Config {
public:
    // 获取单例实例
    static Config& instance();
    
    // DeepSeek API配置
    QString apiKey() const { return m_apiKey; }
    QString apiBaseUrl() const { return m_apiBaseUrl; }
    
    // TTS配置
    int ttsRate() const { return m_ttsRate; }
    int ttsVolume() const { return m_ttsVolume; }
    
    // OCR配置
    int ocrMinSize() const { return m_ocrMinSize; }
    QString ocrEngine() const { return m_ocrEngine; }
    bool ocrDebugMode() const { return m_ocrDebugMode; }
    QString ocrDebugDir() const { return m_ocrDebugDir; }
    
    // TTS引擎配置
    QString ttsEngine() const { return m_ttsEngine; }
    QString ttsVoice() const { return m_ttsVoice; }
    double ttsSpeed() const { return m_ttsSpeed; }
    
    // 配置文件路径
    QString configFile() const { return m_configFile; }
    
    // 加载/保存用户配置
    void loadUserConfig();
    void saveUserConfig();
    
    // 设置OCR引擎
    void setOcrEngine(const QString& engine);
    
    // 设置TTS引擎
    void setTtsEngine(const QString& engine);
    
    // 设置TTS语音
    void setTtsVoice(const QString& voice);
    
    // UI配置
    double windowOpacity() const { return m_windowOpacity; }
    int animationDuration() const { return m_animationDuration; }
    int menuExpandDuration() const { return m_menuExpandDuration; }
    
    // 颜色配置
    QString colorPrimary() const { return "#007AFF"; }
    QString colorSuccess() const { return "#34C759"; }
    QString colorWarning() const { return "#FF9500"; }
    QString colorDanger() const { return "#FF3B30"; }
    QString colorTextDark() const { return "#1a2332"; }
    QString colorTextLight() const { return "#8a9aa8"; }
    QString colorBackground() const { return "rgba(250, 252, 255, 250)"; }
    QString colorGlass() const { return "rgba(240, 244, 248, 230)"; }
    
private:
    Config();
    ~Config() = default;
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
    
    // API配置
    QString m_apiKey;
    QString m_apiBaseUrl;
    
    // TTS配置
    int m_ttsRate;
    int m_ttsVolume;
    
    // OCR配置
    int m_ocrMinSize;
    QString m_ocrEngine;
    bool m_ocrDebugMode;
    QString m_ocrDebugDir;
    
    // TTS引擎配置
    QString m_ttsEngine;
    QString m_ttsVoice;
    double m_ttsSpeed;
    
    // 配置文件
    QString m_configFile;
    
    // UI配置
    double m_windowOpacity;
    int m_animationDuration;
    int m_menuExpandDuration;
};

#endif // CONFIG_H

