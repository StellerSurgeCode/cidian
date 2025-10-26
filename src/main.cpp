#include "DictionaryApp.h"
#include <QApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setApplicationName("辞典");
    app.setQuitOnLastWindowClosed(false);
    
    qDebug() << "辞典 - 智能OCR翻译助手";
    qDebug() << "iOS风格UI设计 | 高精度OCR识别 | 智能翻译 | TTS语音";
    
    DictionaryApp dictionaryApp;
    
    return app.exec();
}

