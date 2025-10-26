#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <QString>

class TextProcessor {
public:
    TextProcessor() = default;
    
    // 清理文本用于TTS
    static QString cleanForTts(const QString& text);
    
    // 预处理OCR文本
    static QString preprocessOcr(const QString& text);
    
    // 判断是否需要AI修正
    static bool needsCorrection(const QString& text, const QString& language = "en");
};

#endif // TEXTPROCESSOR_H

