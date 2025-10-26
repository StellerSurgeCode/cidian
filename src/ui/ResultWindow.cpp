#include "ResultWindow.h"
#include "Components.h"
#include "TtsEngine.h"
#include <QPainter>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QScrollArea>
#include <QScrollBar>
#include <QMouseEvent>
#include <QApplication>
#include <QScreen>
#include <QFont>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QThread>
#include <QDebug>

ResultWindow::ResultWindow(const QString& language, TtsEngine* ttsEngine, QWidget* parent)
    : QWidget(parent)
    , m_language(language)
    , m_ttsEngine(ttsEngine)
    , m_currentWordDetailFrame(nullptr)
    , m_currentWordDetailLayout(nullptr)
    , m_dragging(false)
{
    setAttribute(Qt::WA_DeleteOnClose, false);
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setWindowTitle("辞典");
    setMinimumSize(720, 820);
    
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    setGeometry(screenGeometry.width() - 770, 50, 720, 850);
    
    // 创建容器
    QFrame* container = new QFrame(this);
    container->setStyleSheet(R"(
        QFrame {
            background-color: rgba(245, 248, 252, 230);
            border: 5px solid rgba(255, 255, 255, 250);
            border-radius: 24px;
        }
    )");
    
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(45);
    shadow->setColor(QColor(0, 0, 0, 90));
    shadow->setOffset(0, 10);
    container->setGraphicsEffect(shadow);
    
    QVBoxLayout* mainLayout = new QVBoxLayout();
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // 标题�?
    m_header = new QFrame();
    QString titleColor = (language == "en") ? "#4a7bb0" : "#b04a7b";
    m_header->setStyleSheet(R"(
        QFrame {
            background-color: transparent;
            border: none;
            border-top-left-radius: 24px;
            border-top-right-radius: 24px;
        }
    )");
    m_header->setFixedHeight(70);
    
    QHBoxLayout* headerLayout = new QHBoxLayout();
    headerLayout->setContentsMargins(28, 0, 28, 0);
    headerLayout->setSpacing(0);
    
    QLabel* title = new QLabel("辞典");
    QFont titleFont("Microsoft YaHei UI", 18, QFont::Bold);
    title->setFont(titleFont);
    title->setStyleSheet(QString("color: %1; border: none; padding: 0px;").arg(titleColor));
    title->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    headerLayout->addWidget(title);
    
    headerLayout->addStretch();
    
    QPushButton* closeBtn = new QPushButton("×");
    closeBtn->setFixedSize(42, 42);
    QFont closeBtnFont("Microsoft YaHei UI", 22);
    closeBtn->setFont(closeBtnFont);
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background-color: transparent;
            color: rgba(100, 100, 100, 200);
            border: none;
            border-radius: 21px;
            margin: 0px;
            padding: 0px;
        }
        QPushButton:hover {
            background-color: rgba(200, 200, 200, 100);
            color: rgba(50, 50, 50, 255);
        }
    )");
    connect(closeBtn, &QPushButton::clicked, this, &QWidget::hide);
    headerLayout->addWidget(closeBtn, 0, Qt::AlignVCenter);
    
    m_header->setLayout(headerLayout);
    mainLayout->addWidget(m_header);
    
    // 内容区域
    QWidget* contentWidget = new QWidget();
    QVBoxLayout* contentLayout = new QVBoxLayout();
    contentLayout->setSpacing(20);
    contentLayout->setContentsMargins(25, 25, 25, 25);
    
    // OCR结果
    QFrame* ocrFrame = new QFrame();
    ocrFrame->setStyleSheet(R"(
        QFrame {
            background-color: rgba(255, 255, 255, 180);
            border-radius: 18px;
            border: 4px solid rgba(180, 200, 230, 180);
        }
    )");
    QVBoxLayout* ocrLayout = new QVBoxLayout();
    ocrLayout->setContentsMargins(25, 22, 25, 22);
    ocrLayout->setSpacing(16);
    
    QLabel* ocrLabel = new QLabel("识别文本");
    QFont ocrLabelFont("Microsoft YaHei UI", 15, QFont::Bold);
    ocrLabel->setFont(ocrLabelFont);
    ocrLabel->setStyleSheet("color: #1a2332; border: none;");
    ocrLayout->addWidget(ocrLabel);
    
    m_ocrText = new QTextEdit();
    m_ocrText->setMaximumHeight(100);
    m_ocrText->setReadOnly(true);
    m_ocrText->setStyleSheet(R"(
        QTextEdit {
            background-color: rgba(248, 250, 252, 200);
            border: 3px solid rgba(200, 215, 235, 150);
            border-radius: 12px;
            padding: 16px;
            font-size: 15px;
            font-family: Arial, Microsoft YaHei UI;
            color: #1a2332;
            font-weight: bold;
        }
    )");
    ocrLayout->addWidget(m_ocrText);
    
    m_playOriginalBtn = new QPushButton("播放原文");
    m_playOriginalBtn->setFixedHeight(46);
    QFont playBtnFont("Microsoft YaHei UI", 12, QFont::Bold);
    m_playOriginalBtn->setFont(playBtnFont);
    m_playOriginalBtn->setStyleSheet(R"(
        QPushButton {
            background-color: rgba(90, 130, 190, 200);
            color: white;
            border: 4px solid rgba(255, 255, 255, 230);
            border-radius: 12px;
            padding: 8px 20px;
        }
        QPushButton:hover {
            background-color: rgba(80, 120, 180, 220);
            border: 4px solid rgba(255, 255, 255, 255);
        }
        QPushButton:pressed {
            background-color: rgba(70, 110, 170, 240);
        }
    )");
    connect(m_playOriginalBtn, &QPushButton::clicked, this, &ResultWindow::playOriginal);
    ocrLayout->addWidget(m_playOriginalBtn);
    
    ocrFrame->setLayout(ocrLayout);
    contentLayout->addWidget(ocrFrame);
    
    // 滚动内容
    QFrame* scrollContainer = new QFrame();
    scrollContainer->setStyleSheet(R"(
        QFrame {
            background-color: transparent;
            border: none;
        }
    )");
    QVBoxLayout* scrollContainerLayout = new QVBoxLayout();
    scrollContainerLayout->setContentsMargins(0, 0, 0, 0);
    
    m_contentWidget = new QWidget();
    m_contentWidget->setStyleSheet("background-color: transparent;");
    m_contentLayout = new QVBoxLayout();
    m_contentLayout->setSpacing(15);
    m_contentWidget->setLayout(m_contentLayout);
    
    DraggableScrollArea* scroll = new DraggableScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setWidget(m_contentWidget);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setStyleSheet(R"(
        QScrollArea {
            border: none;
            background-color: transparent;
        }
        QScrollBar:vertical {
            background: rgba(230, 235, 245, 150);
            width: 12px;
            border-radius: 6px;
            margin: 0px;
        }
        QScrollBar::handle:vertical {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 rgba(100, 150, 200, 180),
                stop:1 rgba(80, 130, 180, 200));
            border-radius: 6px;
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 rgba(80, 130, 180, 220),
                stop:1 rgba(60, 110, 160, 240));
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: none;
        }
    )");
    
    scrollContainerLayout->addWidget(scroll);
    scrollContainer->setLayout(scrollContainerLayout);
    contentLayout->addWidget(scrollContainer, 1);
    
    contentWidget->setLayout(contentLayout);
    contentWidget->setStyleSheet(R"(
        background-color: transparent;
        border-bottom-left-radius: 20px;
        border-bottom-right-radius: 20px;
    )");
    mainLayout->addWidget(contentWidget);
    
    container->setLayout(mainLayout);
    
    QVBoxLayout* outerLayout = new QVBoxLayout();
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(container);
    setLayout(outerLayout);
}

void ResultWindow::closeEvent(QCloseEvent* event) {
    hide();
    
    // 清空所有内�?
    m_ocrText->clear();
    
    // 清空解释内容区域
    while (m_contentLayout->count()) {
        QLayoutItem* child = m_contentLayout->takeAt(0);
        if (child->widget()) {
            child->widget()->deleteLater();
        }
        delete child;
    }
    
    m_currentExplanation = "";
    event->ignore();
}

void ResultWindow::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    
    QPropertyAnimation* anim = new QPropertyAnimation(this, "windowOpacity");
    anim->setDuration(300);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void ResultWindow::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (event->pos().y() <= m_header->height()) {
            m_dragging = true;
            m_dragPosition = event->globalPos() - frameGeometry().topLeft();
            event->accept();
        }
    }
}

void ResultWindow::mouseMoveEvent(QMouseEvent* event) {
    if (event->buttons() & Qt::LeftButton && m_dragging) {
        move(event->globalPos() - m_dragPosition);
        event->accept();
    }
}

void ResultWindow::mouseReleaseEvent(QMouseEvent* event) {
    m_dragging = false;
}

void ResultWindow::playOriginal() {
    QString text = m_ocrText->toPlainText();
    if (text.isEmpty()) return;
    
    m_playOriginalBtn->setText("播放中..");
    m_playOriginalBtn->setEnabled(false);
    
    QThread* thread = QThread::create([this, text]() {
        if (m_ttsEngine) {
            m_ttsEngine->playText(text);
        }
        QThread::msleep(500);
        QMetaObject::invokeMethod(this, [this]() {
            m_playOriginalBtn->setText("播放原文");
            m_playOriginalBtn->setEnabled(true);
        }, Qt::QueuedConnection);
    });
    
    thread->start();
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
}

void ResultWindow::playTranslation(const QString& text) {
    if (text.isEmpty() || !m_ttsEngine) return;
    m_ttsEngine->playText(text);
}

QString ResultWindow::getOcrText() const {
    return m_ocrText->toPlainText();
}

void ResultWindow::setOcrText(const QString& text) {
    m_ocrText->setText(text);
}

void ResultWindow::setContent(const QString& ocrResult, const QString& explanation) {
    m_ocrText->setText(ocrResult);
    m_currentExplanation = explanation;
    
    // 清空旧内�?
    while (m_contentLayout->count()) {
        QLayoutItem* item = m_contentLayout->takeAt(0);
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    
    // 解析并提取单词数�?
    QVariantMap wordData = extractWordData(explanation);
    
    // 显示单词知识点（如果有）
    if (!wordData.isEmpty()) {
        qDebug() << "提取到单词数�?" << wordData.keys();
        setWordData(wordData);
    }
    
    // 显示其他内容
    parseAndDisplay(explanation);
}

void ResultWindow::setTranslationContent(const QString& explanation) {
    m_currentExplanation = explanation;
    
    // 清空旧的翻译内容
    while (m_contentLayout->count()) {
        QLayoutItem* item = m_contentLayout->takeAt(0);
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    
    // 解析并提取单词数�?
    QVariantMap wordData = extractWordData(explanation);
    
    // 显示单词知识点（如果有）
    if (!wordData.isEmpty()) {
        qDebug() << "提取到单词数�?" << wordData.keys();
        setWordData(wordData);
    }
    
    // 显示翻译内容
    parseAndDisplay(explanation);
}

void ResultWindow::updateStatus(const QString& statusText) {
    // 清空旧内�?
    while (m_contentLayout->count()) {
        QLayoutItem* item = m_contentLayout->takeAt(0);
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    
    QLabel* statusLabel = new QLabel(statusText);
    QFont font("Microsoft YaHei UI", 13);
    statusLabel->setFont(font);
    statusLabel->setStyleSheet("color: #7f8c8d; padding: 20px;");
    statusLabel->setAlignment(Qt::AlignCenter);
    m_contentLayout->addWidget(statusLabel);
    m_contentLayout->addStretch();
}

QVariantMap ResultWindow::extractWordData(const QString& text) {
    // 查找[WORD_DATA_JSON]...[/WORD_DATA_JSON]标记
    QRegularExpression pattern(R"(\[WORD_DATA_JSON\](.*?)\[/WORD_DATA_JSON\])", 
                              QRegularExpression::DotMatchesEverythingOption);
    QRegularExpressionMatch match = pattern.match(text);
    
    if (match.hasMatch()) {
        QString jsonStr = match.captured(1).trimmed();
        qDebug() << "提取到的JSON字符�?" << jsonStr;
        
        QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            qDebug() << "JSON解析成功";
            return doc.object().toVariantMap();
        } else {
            qDebug() << "JSON解析失败";
        }
    } else {
        qDebug() << "未找到[WORD_DATA_JSON]标记";
    }
    
    return QVariantMap();
}

QString ResultWindow::highlightText(const QString& text) {
    QString result = text;
    
    // [KEY]重点内容[/KEY] -> 红色
    result.replace("[KEY]", "<span style=\"color:#e74c3c; font-weight:bold;\">");
    result.replace("[/KEY]", "</span>");
    
    // [IMP]重要知识点[/IMP] -> 黄色背景
    result.replace("[IMP]", "<span style=\"background-color:#fff3cd; color:#856404; padding:2px 6px; border-radius:3px; font-weight:bold;\">");
    result.replace("[/IMP]", "</span>");
    
    // [NOTE]注意事项[/NOTE] -> 橙色
    result.replace("[NOTE]", "<span style=\"color:#e67e22; font-weight:bold;\">");
    result.replace("[/NOTE]", "</span>");
    
    return result;
}

void ResultWindow::parseAndDisplay(const QString& text) {
    // 移除单词数据JSON部分
    QString cleanedText = text;
    cleanedText.replace(QRegularExpression(R"(\[WORD_DATA_JSON\].*?\[/WORD_DATA_JSON\])", 
                                          QRegularExpression::DotMatchesEverythingOption), "");
    
    QStringList sections = cleanedText.split("##");
    
    for (const QString& section : sections) {
        if (section.trimmed().isEmpty()) continue;
        
        QStringList lines = section.trimmed().split('\n');
        if (lines.isEmpty()) continue;
        
        QString title = lines[0].trimmed();
        QString content;
        if (lines.size() > 1) {
            lines.removeFirst();
            content = lines.join('\n').trimmed();
        }
        
        // 跳过单词知识点section
        if (title.contains(QString::fromUtf8("单词知识点"))) {
            continue;
        }
        
        // 处理高亮标记
        content = highlightText(content);
        
        QFrame* frame = new QFrame();
        frame->setStyleSheet(R"(
            QFrame {
                background-color: rgba(255, 255, 255, 170);
                border-radius: 16px;
                border: 4px solid rgba(200, 220, 240, 150);
            }
        )");
        QVBoxLayout* frameLayout = new QVBoxLayout();
        frameLayout->setContentsMargins(25, 22, 25, 22);
        frameLayout->setSpacing(16);
        
        QLabel* titleLabel = new QLabel(title);
        QFont titleFont("Microsoft YaHei UI", 15, QFont::Bold);
        titleLabel->setFont(titleFont);
        titleLabel->setStyleSheet("color: #1a2332; border: none;");
        frameLayout->addWidget(titleLabel);
        
        if (title.contains("使用示例") || title.contains("例句") || title.contains("相关例句")) {
            // 处理例句
            QStringList sentences;
            for (const QString& line : content.split('\n')) {
                if (line.trimmed().contains('|')) {
                    sentences.append(line.trimmed());
                }
            }
            
            for (const QString& sentence : sentences) {
                SentencePlayer* player = new SentencePlayer(sentence, m_ttsEngine);
                frameLayout->addWidget(player);
            }
        } else if (title.contains("翻译")) {
            // 翻译部分
            QFrame* translationContainer = new QFrame();
            QVBoxLayout* translationLayout = new QVBoxLayout();
            translationLayout->setContentsMargins(0, 0, 0, 0);
            translationLayout->setSpacing(10);
            
            QLabel* contentLabel = new QLabel(content.replace("\n", "<br>"));
            contentLabel->setWordWrap(true);
            QFont contentFont("Microsoft YaHei UI", 13);
            contentLabel->setFont(contentFont);
            contentLabel->setStyleSheet("color: #34495e; line-height: 1.8; border: none; padding: 5px;");
            contentLabel->setTextFormat(Qt::RichText);
            contentLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
            translationLayout->addWidget(contentLabel);
            
            QPushButton* playBtn = new QPushButton("播放翻译");
            playBtn->setFixedHeight(42);
            QFont playBtnFont("Microsoft YaHei UI", 11, QFont::Bold);
            playBtn->setFont(playBtnFont);
            playBtn->setStyleSheet(R"(
                QPushButton {
                    background-color: rgba(80, 180, 120, 180);
                    color: white;
                    border: 3px solid rgba(255, 255, 255, 200);
                    border-radius: 10px;
                }
                QPushButton:hover {
                    background-color: rgba(70, 170, 110, 200);
                    border: 3px solid rgba(255, 255, 255, 240);
                }
                QPushButton:pressed {
                    background-color: rgba(60, 160, 100, 220);
                }
            )");
            
            // 提取纯文本（去除HTML标签�?
            QString plainContent = content;
            plainContent.replace(QRegularExpression("<[^>]+>"), "");
            
            connect(playBtn, &QPushButton::clicked, this, [this, plainContent]() {
                playTranslation(plainContent);
            });
            translationLayout->addWidget(playBtn);
            
            translationContainer->setLayout(translationLayout);
            frameLayout->addWidget(translationContainer);
        } else {
            // 其他内容
            QString displayContent = content;
            
            // 处理Markdown格式
            displayContent.replace(QRegularExpression(R"(\*\*(.+?)\*\*)"), "<b>\\1</b>");
            displayContent.replace(QRegularExpression(R"(\*(.+?)\*)"), "<i>\\1</i>");
            displayContent.replace(QRegularExpression(R"(`(.+?)`)"), 
                                  "<code style=\"background-color:#f0f0f0;padding:2px 4px;border-radius:3px;\">\\1</code>");
            displayContent.replace("\n", "<br>");
            
            QLabel* contentLabel = new QLabel(displayContent);
            contentLabel->setWordWrap(true);
            QFont contentFont("Microsoft YaHei UI", 13);
            contentLabel->setFont(contentFont);
            contentLabel->setStyleSheet("color: #34495e; line-height: 1.8; border: none; padding: 5px;");
            contentLabel->setTextFormat(Qt::RichText);
            contentLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
            contentLabel->setOpenExternalLinks(true);
            frameLayout->addWidget(contentLabel);
        }
        
        frame->setLayout(frameLayout);
        m_contentLayout->addWidget(frame);
    }
    
    m_contentLayout->addStretch();
}

void ResultWindow::setWordData(const QVariantMap& wordData) {
    m_wordData = wordData;
    
    if (wordData.isEmpty()) {
        return;
    }
    
    QFrame* frame = new QFrame();
    frame->setStyleSheet(R"(
        QFrame {
            background-color: rgba(255, 255, 255, 170);
            border-radius: 16px;
            border: 4px solid rgba(200, 220, 240, 150);
        }
    )");
    QVBoxLayout* frameLayout = new QVBoxLayout();
    frameLayout->setContentsMargins(25, 22, 25, 22);
    frameLayout->setSpacing(16);
    
    QLabel* titleLabel = new QLabel(QString::fromUtf8("单词知识点"));
    QFont titleFont("Microsoft YaHei UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #2c5f8d; border: none; padding: 0;");
    frameLayout->addWidget(titleLabel);
    
    QLabel* hintLabel = new QLabel(QString::fromUtf8("点击单词查看详细解释"));
    QFont hintFont("Microsoft YaHei UI", 11);
    hintLabel->setFont(hintFont);
    hintLabel->setStyleSheet("color: #7f8c8d; border: none; padding: 0;");
    frameLayout->addWidget(hintLabel);
    
    QWidget* buttonsWidget = new QWidget();
    buttonsWidget->setStyleSheet("background: transparent; border: none;");
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    buttonsLayout->setSpacing(8);
    buttonsLayout->setContentsMargins(0, 0, 0, 0);
    
    for (auto it = wordData.begin(); it != wordData.end(); ++it) {
        QString word = it.key();
        QVariantMap data = it.value().toMap();
        
        QPushButton* wordBtn = new QPushButton(word);
        QFont btnFont("Arial", 10, QFont::Bold);
        wordBtn->setFont(btnFont);
        wordBtn->setFixedHeight(32);
        wordBtn->setStyleSheet(R"(
            QPushButton {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 rgba(52, 152, 219, 200),
                    stop:1 rgba(41, 128, 185, 220));
                color: white;
                border: 2px solid rgba(255, 255, 255, 150);
                border-radius: 10px;
                padding: 4px 12px;
            }
            QPushButton:hover {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 rgba(41, 128, 185, 220),
                    stop:1 rgba(31, 97, 141, 240));
                border: 2px solid rgba(255, 255, 255, 200);
            }
            QPushButton:pressed {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 rgba(31, 97, 141, 240),
                    stop:1 rgba(21, 67, 96, 255));
            }
        )");
        
        connect(wordBtn, &QPushButton::clicked, this, [this, word, data]() {
            showWordDetailInline(word, data);
        });
        
        buttonsLayout->addWidget(wordBtn);
    }
    
    buttonsLayout->addStretch();
    buttonsWidget->setLayout(buttonsLayout);
    frameLayout->addWidget(buttonsWidget);
    
    m_currentWordDetailFrame = new QFrame();
    m_currentWordDetailFrame->setStyleSheet(R"(
        QFrame {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 rgba(240, 248, 255, 230),
                stop:1 rgba(230, 240, 250, 220));
            border-radius: 12px;
            border: 2px solid rgba(100, 150, 200, 150);
        }
    )");
    m_currentWordDetailLayout = new QVBoxLayout();
    m_currentWordDetailLayout->setContentsMargins(15, 15, 15, 15);
    m_currentWordDetailLayout->setSpacing(8);
    m_currentWordDetailFrame->setLayout(m_currentWordDetailLayout);
    m_currentWordDetailFrame->hide();
    
    frameLayout->addWidget(m_currentWordDetailFrame);
    frame->setLayout(frameLayout);
    m_contentLayout->insertWidget(0, frame);
    
    qDebug() << QString::fromUtf8("单词知识点UI已创建") << wordData.size();
}

void ResultWindow::showWordDetailInline(const QString& word, const QVariantMap& wordData) {
    if (!m_currentWordDetailLayout) {
        qDebug() << QString::fromUtf8("错误: m_currentWordDetailLayout 未初始化");
        return;
    }
    
    qDebug() << QString::fromUtf8("✓ 点击单词:") << word;
    
    // 先隐藏当前详情框,防止重叠
    m_currentWordDetailFrame->hide();
    
    // 彻底清空现有详情(包括布局和控件,防止重叠)
    while (m_currentWordDetailLayout->count()) {
        QLayoutItem* item = m_currentWordDetailLayout->takeAt(0);
        if (item->widget()) {
            item->widget()->deleteLater();
        } else if (item->layout()) {
            // 清空子布局中的所有控件
            QLayout* subLayout = item->layout();
            while (subLayout->count()) {
                QLayoutItem* subItem = subLayout->takeAt(0);
                if (subItem->widget()) {
                    subItem->widget()->deleteLater();
                }
            }
            // 删除子布局本身(使用deleteLater而不是delete)
            subLayout->deleteLater();
        }
    }
    
    // 自动放大窗口以显示更多内容
    expandWindowForDetails();
    
    QHBoxLayout* titleLayout = new QHBoxLayout();
    titleLayout->setSpacing(10);
    
    QLabel* wordTitle = new QLabel(word);
    QFont titleFont("Arial", 18, QFont::Bold);
    wordTitle->setFont(titleFont);
    wordTitle->setStyleSheet("color: #2c3e50; background: transparent;");
    titleLayout->addWidget(wordTitle);
    
    if (m_ttsEngine) {
        QPushButton* playBtn = new QPushButton(QString::fromUtf8("▶"));
        playBtn->setFixedSize(32, 32);
        QFont playFont("Arial", 10, QFont::Bold);
        playBtn->setFont(playFont);
        playBtn->setStyleSheet(R"(
            QPushButton {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 rgba(52, 152, 219, 200),
                    stop:1 rgba(41, 128, 185, 220));
                color: white;
                border: 2px solid rgba(255, 255, 255, 180);
                border-radius: 16px;
            }
            QPushButton:hover {
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 rgba(41, 128, 185, 220),
                    stop:1 rgba(31, 97, 141, 240));
                border: 2px solid rgba(255, 255, 255, 220);
            }
        )");
        
        connect(playBtn, &QPushButton::clicked, this, [this, word]() {
            if (m_ttsEngine) {
                m_ttsEngine->playText(word);
            }
        });
        
        titleLayout->addWidget(playBtn);
    }
    
    titleLayout->addStretch();
    
    QPushButton* closeBtn = new QPushButton(QString::fromUtf8("×"));
    closeBtn->setFixedSize(28, 28);
    QFont closeFont("Arial", 16);
    closeBtn->setFont(closeFont);
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background-color: transparent;
            color: rgba(100, 100, 100, 200);
            border: none;
        }
        QPushButton:hover {
            background-color: rgba(200, 200, 200, 100);
            color: rgba(50, 50, 50, 255);
        }
    )");
    
    connect(closeBtn, &QPushButton::clicked, m_currentWordDetailFrame, &QFrame::hide);
    titleLayout->addWidget(closeBtn);
    
    m_currentWordDetailLayout->addLayout(titleLayout);
    
    QFrame* line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background: rgba(100, 120, 140, 100); max-height: 1px;");
    m_currentWordDetailLayout->addWidget(line);
    
    addEnglishContentInline(wordData, m_currentWordDetailLayout);
    
    // 显示详情区域(在最后显示,确保内容已填充)
    m_currentWordDetailFrame->show();
    qDebug() << QString::fromUtf8("✓ 单词详情已显示");
}

void ResultWindow::addEnglishContentInline(const QVariantMap& data, QVBoxLayout* layout) {
    QStringList contentText;
    
    if (data.contains("phonetic")) {
        contentText.append(QString::fromUtf8("<b style='color:#3498db;'>音标:</b> %1").arg(data["phonetic"].toString()));
    }
    
    if (data.contains("translation")) {
        contentText.append(QString::fromUtf8("<b style='color:#e74c3c;'>翻译:</b> %1").arg(data["translation"].toString()));
    }
    
    if (data.contains("pos")) {
        contentText.append(QString::fromUtf8("<b style='color:#9b59b6;'>词性:</b> %1").arg(data["pos"].toString()));
    }
    
    if (data.contains("difficulty_level")) {
        contentText.append(QString::fromUtf8("<b style='color:#f39c12;'>难度:</b> %1").arg(data["difficulty_level"].toString()));
    }
    
    if (data.contains("word_forms") && data["word_forms"].toMap().size() > 0) {
        QVariantMap wordForms = data["word_forms"].toMap();
        QStringList formsList;
        
        QStringList formOrder;
        formOrder << QString::fromUtf8("第三人称单数") << QString::fromUtf8("现在分词") 
                  << QString::fromUtf8("过去式") << QString::fromUtf8("过去分词") 
                  << QString::fromUtf8("复数") << QString::fromUtf8("比较级") << QString::fromUtf8("最高级");
        
        for (const QString& formName : formOrder) {
            if (wordForms.contains(formName) && !wordForms[formName].toString().isEmpty()) {
                formsList.append(QString::fromUtf8("• <span style='color:#16a085;'>%1:</span> %2")
                               .arg(formName, wordForms[formName].toString()));
            }
        }
        
        if (!formsList.isEmpty()) {
            QString formsText = formsList.join("<br>");
            contentText.append(QString::fromUtf8("<b style='color:#16a085;'>单词形式变化:</b><br>%1").arg(formsText));
        }
    }
    
    if (data.contains("grammar_notes")) {
        QString grammarText = highlightText(data["grammar_notes"].toString());
        contentText.append(QString::fromUtf8("<b style='color:#8e44ad;'>语法要点:</b> %1").arg(grammarText));
    }
    
    if (data.contains("definitions") && data["definitions"].toList().size() > 0) {
        QStringList defs;
        for (const QVariant& def : data["definitions"].toList()) {
            defs.append(QString::fromUtf8("• %1").arg(highlightText(def.toString())));
        }
        contentText.append(QString::fromUtf8("<b style='color:#2c3e50;'>定义:</b><br>%1").arg(defs.join("<br>")));
    }
    
    if (data.contains("phrases") && data["phrases"].toList().size() > 0) {
        QStringList phrases;
        for (const QVariant& phrase : data["phrases"].toList()) {
            phrases.append(QString::fromUtf8("• %1").arg(highlightText(phrase.toString())));
        }
        contentText.append(QString::fromUtf8("<b style='color:#d35400;'>常用短语:</b><br>%1").arg(phrases.join("<br>")));
    }
    
    if (data.contains("collocations") && data["collocations"].toList().size() > 0) {
        QStringList colls;
        for (const QVariant& coll : data["collocations"].toList()) {
            colls.append(QString::fromUtf8("• %1").arg(highlightText(coll.toString())));
        }
        contentText.append(QString::fromUtf8("<b style='color:#e67e22;'>常见搭配:</b><br>%1").arg(colls.join("<br>")));
    }
    
    if (data.contains("synonyms") && data["synonyms"].toList().size() > 0) {
        QStringList syns;
        for (const QVariant& syn : data["synonyms"].toList()) {
            syns.append(syn.toString());
        }
        contentText.append(QString::fromUtf8("<b style='color:#27ae60;'>同义词:</b> %1").arg(syns.join(", ")));
    }
    
    if (data.contains("antonyms") && data["antonyms"].toList().size() > 0) {
        QStringList ants;
        for (const QVariant& ant : data["antonyms"].toList()) {
            ants.append(ant.toString());
        }
        contentText.append(QString::fromUtf8("<b style='color:#c0392b;'>反义词:</b> %1").arg(ants.join(", ")));
    }
    
    if (data.contains("usage_notes")) {
        QString usageText = highlightText(data["usage_notes"].toString());
        contentText.append(QString::fromUtf8("<b style='color:#e74c3c;'>使用提示:</b> %1").arg(usageText));
    }
    
    QLabel* contentLabel = new QLabel(contentText.join("<br><br>"));
    QFont contentFont("Microsoft YaHei UI", 13);
    contentLabel->setFont(contentFont);
    contentLabel->setStyleSheet("color: #2c3e50; background: transparent;");
    contentLabel->setWordWrap(true);
    contentLabel->setTextFormat(Qt::RichText);
    contentLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(contentLabel);
}

void ResultWindow::expandWindowForDetails() {
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    
    // 计算新的窗口尺寸(85%屏幕宽度, 90%屏幕高度)
    int newWidth = static_cast<int>(screenGeometry.width() * 0.85);
    int newHeight = static_cast<int>(screenGeometry.height() * 0.90);
    
    // 限制最小和最大尺寸(不要全屏,留出边距)
    newWidth = qMax(1000, qMin(newWidth, screenGeometry.width() - 80));
    newHeight = qMax(750, qMin(newHeight, screenGeometry.height() - 80));
    
    // 居中显示
    int newX = (screenGeometry.width() - newWidth) / 2;
    int newY = (screenGeometry.height() - newHeight) / 2;
    
    // 平滑动画调整窗口大小和位置
    QPropertyAnimation* resizeAnimation = new QPropertyAnimation(this, "geometry");
    resizeAnimation->setDuration(300);
    resizeAnimation->setStartValue(geometry());
    resizeAnimation->setEndValue(QRect(newX, newY, newWidth, newHeight));
    resizeAnimation->setEasingCurve(QEasingCurve::OutCubic);
    resizeAnimation->start(QAbstractAnimation::DeleteWhenStopped);
    
    qDebug() << QString::fromUtf8("窗口已放大至:") << newWidth << "x" << newHeight;
}

