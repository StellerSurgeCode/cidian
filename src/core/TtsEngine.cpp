#include "TtsEngine.h"
#include "Config.h"
#include <QProcess>
#include <QTemporaryFile>
#include <QDebug>
#include <QThread>

#ifdef Q_OS_WIN
#include <windows.h>
#include <sapi.h>
#endif

TtsEngine::TtsEngine(QObject* parent)
    : QObject(parent)
{
    m_engineType = Config::instance().ttsEngine();
    qDebug() << "TTS引擎初始化:" << m_engineType;
}

TtsEngine::~TtsEngine() {
}

void TtsEngine::playText(const QString& text, const QString& language) {
    if (text.isEmpty()) {
        return;
    }
    
    // 只播放英文
    if (language != "en") {
        qDebug() << "跳过中文TTS播放";
        return;
    }
    
    if (m_engineType == "onnx") {
        playWithOnnx(text, language);
    } else if (m_engineType == "edge") {
        playWithEdgeTts(text, language);
    } else {
        playWithSapi(text, language);
    }
}

void TtsEngine::reloadEngine() {
    Config::instance().loadUserConfig();
    m_engineType = Config::instance().ttsEngine();
    qDebug() << "TTS引擎重新加载:" << m_engineType;
}

void TtsEngine::playWithEdgeTts(const QString& text, const QString& language) {
    // Edge TTS需要Python edge-tts库，这里简化处理
    qDebug() << "Edge TTS暂未实现，回退到Windows SAPI";
    playWithSapi(text, language);
}

void TtsEngine::playWithSapi(const QString& text, const QString& language) {
#ifdef Q_OS_WIN
    // 在新线程中播放，避免阻塞主线程
    QThread* thread = QThread::create([text, language]() {
        CoInitialize(NULL);
        
        ISpVoice* pVoice = NULL;
        HRESULT hr = CoCreateInstance(CLSID_SpVoice, NULL, CLSCTX_ALL, IID_ISpVoice, (void**)&pVoice);
        
        if (SUCCEEDED(hr)) {
            // 设置语速和音量
            pVoice->SetRate(0);  // 正常语速
            pVoice->SetVolume(100);
            
            // 尝试选择更好的英文语音
            ISpObjectTokenCategory* pCategory = NULL;
            hr = CoCreateInstance(CLSID_SpObjectTokenCategory, NULL, CLSCTX_ALL, IID_ISpObjectTokenCategory, (void**)&pCategory);
            
            if (SUCCEEDED(hr)) {
                hr = pCategory->SetId(SPCAT_VOICES, FALSE);
                
                if (SUCCEEDED(hr)) {
                    IEnumSpObjectTokens* pEnum = NULL;
                    hr = pCategory->EnumTokens(NULL, NULL, &pEnum);
                    
                    if (SUCCEEDED(hr)) {
                        ISpObjectToken* pToken = NULL;
                        while (pEnum->Next(1, &pToken, NULL) == S_OK) {
                            WCHAR* pDesc = NULL;
                            pToken->GetStringValue(NULL, &pDesc);
                            
                            QString voiceName = QString::fromWCharArray(pDesc);
                            if (voiceName.contains("David", Qt::CaseInsensitive) || 
                                voiceName.contains("Zira", Qt::CaseInsensitive)) {
                                pVoice->SetVoice(pToken);
                                CoTaskMemFree(pDesc);
                                pToken->Release();
                                break;
                            }
                            
                            CoTaskMemFree(pDesc);
                            pToken->Release();
                        }
                        pEnum->Release();
                    }
                }
                pCategory->Release();
            }
            
            // 播放文本
            std::wstring wtext = text.toStdWString();
            pVoice->Speak(wtext.c_str(), 0, NULL);
            
            pVoice->Release();
        }
        
        CoUninitialize();
    });
    
    thread->start();
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
#else
    qDebug() << "Windows SAPI仅在Windows平台可用";
#endif
}

void TtsEngine::playWithOnnx(const QString& text, const QString& language) {
    // ONNX TTS需要实现，这里暂时回退到SAPI
    qDebug() << "ONNX TTS暂未完全实现，回退到Windows SAPI";
    playWithSapi(text, language);
}

