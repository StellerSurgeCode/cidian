#include "TranslationEngine.h"
#include "Config.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QEventLoop>
#include <QTimer>
#include <QDebug>

TranslationWorker::TranslationWorker(const QString& text, const QString& language, bool isCorrection)
    : m_text(text)
    , m_language(language)
    , m_isCorrection(isCorrection)
    , m_networkManager(new QNetworkAccessManager(this))
{
}

void TranslationWorker::process() {
    QString systemPrompt;
    QString userPrompt;
    int maxTokens;
    double temperature;
    
    if (m_isCorrection) {
        // 文本修正提示词
        systemPrompt = "你是一个OCR文本修正专家。你的任务是修正OCR识别中的错误，包括：\n"
                      "1. 去除单词中间的多余空格\n"
                      "2. 纠正常见的OCR错误\n"
                      "3. 修正拼写错误\n"
                      "4. 保持原文的语义和结构\n\n"
                      "重要规则：\n"
                      "- 只输出修正后的文本，不要有任何解释或额外内容\n"
                      "- 如果原文本完全正确，直接返回原文\n"
                      "- 保持原文的大小写格式";
        
        userPrompt = QString("请修正以下OCR识别的文本：\n\n%1").arg(m_text);
        maxTokens = 200;
        temperature = 0.3;
    } else {
        // 翻译提示词（与Python版本一致）
        systemPrompt = "你是一个专业的语言学习助手，擅长详细解释文本内容。\n\n"
                      "请严格按照以下格式输出，并使用特殊标记标注重点：\n"
                      "- 使用 [KEY]重点内容[/KEY] 标记重点单词或短语（将显示为红色）\n"
                      "- 使用 [IMP]重要知识点[/IMP] 标记重要知识点（将显示为黄色背景）\n"
                      "- 使用 [NOTE]注意事项[/NOTE] 标记需要注意的内容（将显示为橙色）\n\n"
                      "## 翻译\n"
                      "[如果是英文，提供中文翻译；如果是中文，提供英文翻译]\n\n"
                      "## 词性与语法分析\n"
                      "[详细分析关键词的词性、时态、语态、语法结构等]\n"
                      "[使用[KEY]标记重点单词，使用[IMP]标记重要语法点]\n\n"
                      "## 核心知识点\n"
                      "[列出重要的语法考点、固定搭配、用法要点]\n"
                      "[每个知识点用[IMP]标记]\n\n"
                      "## 使用示例\n"
                      "[提供3-5个实际应用例句，格式为：原文 | 翻译]\n\n"
                      "## 常见搭配与短语\n"
                      "[列出相关的常用词组和固定搭配]\n"
                      "[用[KEY]标记重点搭配]\n\n"
                      "## 易错提示\n"
                      "[指出学习和使用时容易出错的地方]\n"
                      "[用[NOTE]标记每个易错点]\n\n"
                      "## 单词知识点\n"
                      "[WORD_DATA_JSON]\n"
                      "{\n"
                      "  \"单词1\": {\n"
                      "    \"word\": \"单词原文（如果输入是英文则为英文单词，如果输入是中文则为翻译后的英文单词）\",\n"
                      "    \"phonetic\": \"音标\",\n"
                      "    \"translation\": \"中文翻译\",\n"
                      "    \"pos\": \"词性\",\n"
                      "    \"word_forms\": {\n"
                      "      \"第三人称单数\": \"形式\",\n"
                      "      \"现在分词\": \"形式\",\n"
                      "      \"过去式\": \"形式\",\n"
                      "      \"过去分词\": \"形式\",\n"
                      "      \"复数\": \"形式\",\n"
                      "      \"比较级\": \"形式\",\n"
                      "      \"最高级\": \"形式\"\n"
                      "    },\n"
                      "    \"definitions\": [\"定义1\", \"定义2\"],\n"
                      "    \"phrases\": [\"短语1 | 中文\", \"短语2 | 中文\"],\n"
                      "    \"synonyms\": [\"同义词1\", \"同义词2\"],\n"
                      "    \"antonyms\": [\"反义词1\", \"反义词2\"],\n"
                      "    \"usage_notes\": \"使用[KEY]和[IMP]标记的使用提示\",\n"
                      "    \"collocations\": [\"搭配1\", \"搭配2\"],\n"
                      "    \"grammar_notes\": \"使用[KEY]和[IMP]标记的语法要点\",\n"
                      "    \"difficulty_level\": \"难度等级\"\n"
                      "  }\n"
                      "}\n"
                      "[/WORD_DATA_JSON]\n\n"
                      "注意：\n"
                      "1. 不要使用emoji表情符号\n"
                      "2. 必须使用[KEY]、[IMP]、[NOTE]标记来标注重点\n"
                      "3. 自动识别输入语言：\n"
                      "   - 如果输入主要是英文，翻译成中文，单词知识点分析英文原文中的重要单词\n"
                      "   - 如果输入主要是中文，翻译成英文，单词知识点必须分析翻译后的英文句子中的重要英文单词，不要分析中文词语\n"
                      "4. 单词知识点必须包含在[WORD_DATA_JSON]和[/WORD_DATA_JSON]标记之间\n"
                      "5. 只分析重要的、有学习价值的单词（3-8个），不要分析所有单词\n"
                      "6. 在word_forms、usage_notes、grammar_notes等字段中使用[KEY]和[IMP]标记\n"
                      "7. 重要：如果输入是中文，单词知识点中的word字段必须是英文单词，不能是中文";
        
        userPrompt = QString("请详细解释以下内容，并提供重要单词的知识点：\n\n%1").arg(m_text);
        maxTokens = 6000;
        temperature = 0.7;
    }
    
    // 构建请求JSON
    QJsonObject messageSystem;
    messageSystem["role"] = "system";
    messageSystem["content"] = systemPrompt;
    
    QJsonObject messageUser;
    messageUser["role"] = "user";
    messageUser["content"] = userPrompt;
    
    QJsonArray messages;
    messages.append(messageSystem);
    messages.append(messageUser);
    
    QJsonObject requestJson;
    requestJson["model"] = "deepseek-chat";
    requestJson["messages"] = messages;
    requestJson["temperature"] = temperature;
    requestJson["max_tokens"] = maxTokens;
    
    QJsonDocument doc(requestJson);
    QByteArray requestData = doc.toJson();
    
    // 发送请求
    QNetworkRequest request(QUrl(Config::instance().apiBaseUrl()));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QString("Bearer %1").arg(Config::instance().apiKey()).toUtf8());
    
    QNetworkReply* reply = m_networkManager->post(request, requestData);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        handleNetworkReply(reply);
    });
}

void TranslationWorker::handleNetworkReply(QNetworkReply* reply) {
    reply->deleteLater();
    
    if (reply->error() != QNetworkReply::NoError) {
        emit error(QString("网络请求失败: %1").arg(reply->errorString()));
        return;
    }
    
    QByteArray responseData = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    
    if (!doc.isObject()) {
        emit error("API响应格式错误");
        return;
    }
    
    QJsonObject obj = doc.object();
    
    if (!obj.contains("choices") || !obj["choices"].isArray()) {
        emit error("API响应缺少choices字段");
        return;
    }
    
    QJsonArray choices = obj["choices"].toArray();
    if (choices.isEmpty()) {
        emit error("API响应choices为空");
        return;
    }
    
    QJsonObject firstChoice = choices[0].toObject();
    if (!firstChoice.contains("message")) {
        emit error("API响应缺少message字段");
        return;
    }
    
    QJsonObject message = firstChoice["message"].toObject();
    QString content = message["content"].toString();
    
    qDebug() << "API响应内容:" << content;
    
    emit finished(content);
}

TranslationEngine::TranslationEngine(QObject* parent)
    : QObject(parent)
    , m_workerThread(nullptr)
{
}

TranslationEngine::~TranslationEngine() {
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
        m_workerThread->deleteLater();
    }
}

void TranslationEngine::translate(const QString& text, const QString& language) {
    // 清理旧线程
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
        m_workerThread->deleteLater();
        m_workerThread = nullptr;
    }
    
    // 创建新线程
    m_workerThread = new QThread();
    TranslationWorker* worker = new TranslationWorker(text, language, false);
    worker->moveToThread(m_workerThread);
    
    connect(m_workerThread, &QThread::started, worker, &TranslationWorker::process);
    connect(worker, &TranslationWorker::finished, this, &TranslationEngine::finished);
    connect(worker, &TranslationWorker::error, this, &TranslationEngine::error);
    connect(worker, &TranslationWorker::finished, m_workerThread, &QThread::quit);
    connect(worker, &TranslationWorker::error, m_workerThread, &QThread::quit);
    connect(m_workerThread, &QThread::finished, worker, &QObject::deleteLater);
    
    m_workerThread->start();
}

void TranslationEngine::correct(const QString& text, const QString& language) {
    // 清理旧线程
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
        m_workerThread->deleteLater();
        m_workerThread = nullptr;
    }
    
    // 创建新线程
    m_workerThread = new QThread();
    TranslationWorker* worker = new TranslationWorker(text, language, true);
    worker->moveToThread(m_workerThread);
    
    connect(m_workerThread, &QThread::started, worker, &TranslationWorker::process);
    // 修正结果发出 correctionFinished 信号
    connect(worker, &TranslationWorker::finished, this, &TranslationEngine::correctionFinished);
    connect(worker, &TranslationWorker::error, this, &TranslationEngine::error);
    connect(worker, &TranslationWorker::finished, m_workerThread, &QThread::quit);
    connect(worker, &TranslationWorker::error, m_workerThread, &QThread::quit);
    connect(m_workerThread, &QThread::finished, worker, &QObject::deleteLater);
    
    m_workerThread->start();
}

