#include "OcrEngine.h"
#include "Config.h"
#include <QDebug>
#include <QBuffer>
#include <QPainter>
#include <QFile>

#ifdef Q_OS_WIN
#include <windows.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Ocr.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Globalization.h>

using namespace winrt;
using namespace Windows::Foundation;
using namespace Windows::Foundation::Collections;
namespace WinRTOcr = Windows::Media::Ocr;
using namespace Windows::Graphics::Imaging;
using namespace Windows::Storage::Streams;
using namespace Windows::Globalization;

// 辅助函数以避免C3779错误
namespace {
    template<typename T>
    uint32_t GetVectorSize(const IVectorView<T>& vec) {
        return vec.Size();
    }
    
    template<typename T>
    T GetVectorAt(const IVectorView<T>& vec, uint32_t index) {
        return vec.GetAt(index);
    }
}
#endif

OcrWorker::OcrWorker(const QImage& image, const QString& language)
    : m_image(image)
    , m_language(language)
{
}

void OcrWorker::process() {
    QString engine = Config::instance().ocrEngine();
    QString result;
    
    if (engine == "onnx") {
        result = recognizeWithOnnx();
    } else {
        result = recognizeWithWindows();
    }
    
    if (!result.isEmpty() && !result.startsWith("OCR识别错误")) {
        emit finished(result);
    } else {
        emit error(result.isEmpty() ? "未识别到文本" : result);
    }
}

QImage OcrWorker::preprocessImage(const QImage& image) {
    // 转换为RGB格式
    QImage processedImage = image.convertToFormat(QImage::Format_RGB888);
    
    // 如果图像太小，放大
    int minSize = Config::instance().ocrMinSize();
    if (processedImage.width() < minSize || processedImage.height() < minSize) {
        double scale = 2.5;
        int newWidth = static_cast<int>(processedImage.width() * scale);
        int newHeight = static_cast<int>(processedImage.height() * scale);
        processedImage = processedImage.scaled(newWidth, newHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    
    return processedImage;
}

QString OcrWorker::recognizeWithWindows() {
#ifdef Q_OS_WIN
    try {
        init_apartment();
        
        // 预处理图像
        QImage processedImage = preprocessImage(m_image);
        
        // 转换为BMP格式
        QByteArray bmpData;
        QBuffer buffer(&bmpData);
        buffer.open(QIODevice::WriteOnly);
        processedImage.save(&buffer, "BMP");
        buffer.close();
        
        // 创建WinRT流
        InMemoryRandomAccessStream stream;
        DataWriter writer(stream);
        writer.WriteBytes(array_view<const uint8_t>(reinterpret_cast<const uint8_t*>(bmpData.constData()), bmpData.size()));
        writer.StoreAsync().get();
        writer.FlushAsync().get();
        stream.Seek(0);
        
        // 解码图像
        BitmapDecoder decoder = BitmapDecoder::CreateAsync(stream).get();
        SoftwareBitmap bitmap = decoder.GetSoftwareBitmapAsync().get();
        
        // 创建OCR引擎
        hstring langCode = m_language == "en" ? L"en-US" : L"zh-CN";
        Language lang(langCode);
        WinRTOcr::OcrEngine engine = WinRTOcr::OcrEngine::TryCreateFromLanguage(lang);
        
        if (!engine) {
            // 使用默认语言
            auto availableLanguages = WinRTOcr::OcrEngine::AvailableRecognizerLanguages();
            uint32_t langCount = GetVectorSize(availableLanguages);
            if (langCount > 0) {
                Language firstLang = GetVectorAt(availableLanguages, 0);
                engine = WinRTOcr::OcrEngine::TryCreateFromLanguage(firstLang);
            } else {
                return "OCR识别错误: OCR引擎不可用";
            }
        }
        
        // 执行识别
        WinRTOcr::OcrResult result = engine.RecognizeAsync(bitmap).get();
        
        // 提取文本
        QStringList textLines;
        auto lines = result.Lines();
        uint32_t lineCount = GetVectorSize(lines);
        for (uint32_t i = 0; i < lineCount; ++i) {
            WinRTOcr::OcrLine line = GetVectorAt(lines, i);
            textLines.append(QString::fromStdWString(line.Text().c_str()));
        }
        
        return textLines.join(" ");
        
    } catch (const std::exception& e) {
        return QString("OCR识别错误: %1").arg(e.what());
    }
#else
    return "OCR识别错误: Windows OCR仅在Windows平台可用";
#endif
}

QString OcrWorker::recognizeWithOnnx() {
    // ONNX OCR实现 - 这里简化处理，实际需要使用ONNXRuntime
    qDebug() << "ONNX OCR暂未完全实现，回退到Windows OCR";
    return recognizeWithWindows();
}

OcrEngine::OcrEngine(QObject* parent)
    : QObject(parent)
    , m_workerThread(nullptr)
{
}

OcrEngine::~OcrEngine() {
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
        m_workerThread->deleteLater();
    }
}

void OcrEngine::recognize(const QImage& image, const QString& language) {
    // 清理旧线程
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
        m_workerThread->deleteLater();
        m_workerThread = nullptr;
    }
    
    // 创建新线程
    m_workerThread = new QThread();
    OcrWorker* worker = new OcrWorker(image, language);
    worker->moveToThread(m_workerThread);
    
    connect(m_workerThread, &QThread::started, worker, &OcrWorker::process);
    connect(worker, &OcrWorker::finished, this, &OcrEngine::finished);
    connect(worker, &OcrWorker::error, this, &OcrEngine::error);
    connect(worker, &OcrWorker::finished, m_workerThread, &QThread::quit);
    connect(worker, &OcrWorker::error, m_workerThread, &QThread::quit);
    connect(m_workerThread, &QThread::finished, worker, &QObject::deleteLater);
    
    m_workerThread->start();
}

bool OcrEngine::checkAvailability() {
#ifdef Q_OS_WIN
    try {
        init_apartment();
        auto availableLanguages = WinRTOcr::OcrEngine::AvailableRecognizerLanguages();
        uint32_t langCount = GetVectorSize(availableLanguages);
        bool available = langCount > 0;
        qDebug() << "Windows OCR可用性:" << available;
        return available;
    } catch (...) {
        qDebug() << "Windows OCR不可用";
        return false;
    }
#else
    qDebug() << "非Windows平台，Windows OCR不可用";
    return false;
#endif
}

