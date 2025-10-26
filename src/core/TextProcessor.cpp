#include "TextProcessor.h"
#include <QRegularExpression>

QString TextProcessor::cleanForTts(const QString& text) {
    QString result = text;
    
    // 移除Markdown标题
    result.replace(QRegularExpression("#+ +"), "");
    
    // 移除粗体和斜体
    result.replace(QRegularExpression("\\*\\*\\*(.+?)\\*\\*\\*"), "\\1");
    result.replace(QRegularExpression("\\*\\*(.+?)\\*\\*"), "\\1");
    result.replace(QRegularExpression("\\*(.+?)\\*"), "\\1");
    result.replace(QRegularExpression("__(.+?)__"), "\\1");
    result.replace(QRegularExpression("_(.+?)_"), "\\1");
    
    // 移除代码块
    result.replace(QRegularExpression("```[\\s\\S]*?```"), "");
    result.replace(QRegularExpression("`(.+?)`"), "\\1");
    
    // 移除链接
    result.replace(QRegularExpression("\\[(.+?)\\]\\(.+?\\)"), "\\1");
    
    // 移除列表符号
    result.replace(QRegularExpression("^\\s*[-*+]\\s+", QRegularExpression::MultilineOption), "");
    result.replace(QRegularExpression("^\\s*\\d+\\.\\s+", QRegularExpression::MultilineOption), "");
    
    // 移除引用
    result.replace(QRegularExpression("^\\s*>\\s+", QRegularExpression::MultilineOption), "");
    
    // 清理空行
    result.replace(QRegularExpression("\\n{3,}"), "\n\n");
    
    return result.trimmed();
}

QString TextProcessor::preprocessOcr(const QString& text) {
    QString result = text.trimmed();
    
    // 合并多余空格
    result.replace(QRegularExpression("\\s+"), " ");
    
    // 移除特殊符号两侧的空格
    result.replace(QRegularExpression("\\s+[`~!@#$%^&*()_+=\\[\\]{}|\\\\:\";<>?,./]\\s+"), " ");
    
    return result.trimmed();
}

bool TextProcessor::needsCorrection(const QString& text, const QString& language) {
    if (language == "en") {
        // 检查单词内部是否有空格
        QRegularExpression internalSpaces("[a-zA-Z]\\s+[a-zA-Z]");
        bool hasInternalSpaces = internalSpaces.match(text).hasMatch();
        
        // 检查常见混淆字符
        QRegularExpression confusion("[0O]{2,}|[1lI]{3,}");
        bool hasConfusion = confusion.match(text).hasMatch();
        
        // 计算标点符号比例
        int punctCount = 0;
        QString punctuation = ".,;:!?";
        for (QChar c : text) {
            if (punctuation.contains(c)) {
                punctCount++;
            }
        }
        double punctRatio = static_cast<double>(punctCount) / qMax(text.length(), 1);
        
        return hasInternalSpaces || hasConfusion || (punctRatio > 0.3);
    } else {
        // 中文：计算空格比例
        int spaceCount = text.count(' ');
        double spaceRatio = static_cast<double>(spaceCount) / qMax(text.length(), 1);
        return spaceRatio > 0.2;
    }
}

