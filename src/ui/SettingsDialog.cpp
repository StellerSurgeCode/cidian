#include "SettingsDialog.h"
#include "Config.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QFont>

SettingsDialog::SettingsDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("设置");
    setWindowFlags(Qt::Dialog | Qt::WindowCloseButtonHint);
    setModal(true);
    setFixedSize(480, 550);
    
    QVBoxLayout* layout = new QVBoxLayout();
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);
    
    // 标题
    QLabel* titleLabel = new QLabel("OCR 引擎设置");
    QFont titleFont("Microsoft YaHei UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #2c3e50; padding: 10px 0;");
    layout->addWidget(titleLabel);
    
    // 分隔线
    QFrame* line1 = new QFrame();
    line1->setFrameShape(QFrame::HLine);
    line1->setFrameShadow(QFrame::Sunken);
    line1->setStyleSheet("background-color: #dce4ec;");
    layout->addWidget(line1);
    
    // OCR 引擎选择
    QLabel* ocrLabel = new QLabel("选择 OCR 识别引擎：");
    QFont labelFont("Microsoft YaHei UI", 11);
    ocrLabel->setFont(labelFont);
    ocrLabel->setStyleSheet("color: #34495e; padding: 10px 0;");
    layout->addWidget(ocrLabel);
    
    // 单选按钮组
    m_ocrButtonGroup = new QButtonGroup(this);
    
    // Windows OCR 选项
    QHBoxLayout* windowsLayout = new QHBoxLayout();
    m_windowsRadio = new QRadioButton("Windows OCR");
    QFont radioFont("Microsoft YaHei UI", 10);
    m_windowsRadio->setFont(radioFont);
    m_windowsRadio->setStyleSheet(R"(
        QRadioButton {
            color: #2c3e50;
            padding: 8px;
        }
        QRadioButton::indicator {
            width: 18px;
            height: 18px;
        }
    )");
    QLabel* windowsDesc = new QLabel("(系统自带，快速轻量)");
    QFont descFont("Microsoft YaHei UI", 9);
    windowsDesc->setFont(descFont);
    windowsDesc->setStyleSheet("color: #7f8c8d; padding-left: 5px;");
    windowsLayout->addWidget(m_windowsRadio);
    windowsLayout->addWidget(windowsDesc);
    windowsLayout->addStretch();
    layout->addLayout(windowsLayout);
    
    // ONNX OCR 选项
    QHBoxLayout* onnxLayout = new QHBoxLayout();
    m_onnxRadio = new QRadioButton("ONNX OCR");
    m_onnxRadio->setFont(radioFont);
    m_onnxRadio->setStyleSheet(R"(
        QRadioButton {
            color: #2c3e50;
            padding: 8px;
        }
        QRadioButton::indicator {
            width: 18px;
            height: 18px;
        }
    )");
    QLabel* onnxDesc = new QLabel("(PaddleOCR，支持中英文)");
    onnxDesc->setFont(descFont);
    onnxDesc->setStyleSheet("color: #27ae60; padding-left: 5px;");
    onnxLayout->addWidget(m_onnxRadio);
    onnxLayout->addWidget(onnxDesc);
    onnxLayout->addStretch();
    layout->addLayout(onnxLayout);
    
    m_ocrButtonGroup->addButton(m_windowsRadio);
    m_ocrButtonGroup->addButton(m_onnxRadio);
    
    // 分隔线
    QFrame* line2 = new QFrame();
    line2->setFrameShape(QFrame::HLine);
    line2->setFrameShadow(QFrame::Sunken);
    line2->setStyleSheet("background-color: #dce4ec;");
    layout->addWidget(line2);
    
    // TTS 引擎选择
    QLabel* ttsLabel = new QLabel("选择 TTS 语音引擎：");
    ttsLabel->setFont(labelFont);
    ttsLabel->setStyleSheet("color: #34495e; padding: 10px 0;");
    layout->addWidget(ttsLabel);
    
    // TTS 单选按钮组
    m_ttsButtonGroup = new QButtonGroup(this);
    
    // Edge TTS 选项
    QHBoxLayout* edgeLayout = new QHBoxLayout();
    m_edgeRadio = new QRadioButton("Edge TTS");
    m_edgeRadio->setFont(radioFont);
    m_edgeRadio->setStyleSheet(R"(
        QRadioButton {
            color: #2c3e50;
            padding: 8px;
        }
        QRadioButton::indicator {
            width: 18px;
            height: 18px;
        }
    )");
    QLabel* edgeDesc = new QLabel("(微软云端，自然流畅)");
    edgeDesc->setFont(descFont);
    edgeDesc->setStyleSheet("color: #7f8c8d; padding-left: 5px;");
    edgeLayout->addWidget(m_edgeRadio);
    edgeLayout->addWidget(edgeDesc);
    edgeLayout->addStretch();
    layout->addLayout(edgeLayout);
    
    // Windows SAPI 选项
    QHBoxLayout* sapiLayout = new QHBoxLayout();
    m_sapiRadio = new QRadioButton("Windows SAPI");
    m_sapiRadio->setFont(radioFont);
    m_sapiRadio->setStyleSheet(R"(
        QRadioButton {
            color: #2c3e50;
            padding: 8px;
        }
        QRadioButton::indicator {
            width: 18px;
            height: 18px;
        }
    )");
    QLabel* sapiDesc = new QLabel("(系统自带，快速)");
    sapiDesc->setFont(descFont);
    sapiDesc->setStyleSheet("color: #7f8c8d; padding-left: 5px;");
    sapiLayout->addWidget(m_sapiRadio);
    sapiLayout->addWidget(sapiDesc);
    sapiLayout->addStretch();
    layout->addLayout(sapiLayout);
    
    // ONNX TTS 选项
    QHBoxLayout* onnxTtsLayout = new QHBoxLayout();
    m_onnxTtsRadio = new QRadioButton("本地 ONNX TTS");
    m_onnxTtsRadio->setFont(radioFont);
    m_onnxTtsRadio->setStyleSheet(R"(
        QRadioButton {
            color: #2c3e50;
            padding: 8px;
        }
        QRadioButton::indicator {
            width: 18px;
            height: 18px;
        }
    )");
    connect(m_onnxTtsRadio, &QRadioButton::toggled, this, &SettingsDialog::onTtsEngineChanged);
    QLabel* onnxTtsDesc = new QLabel("(Kitten TTS，超自然)");
    onnxTtsDesc->setFont(descFont);
    onnxTtsDesc->setStyleSheet("color: #7f8c8d; padding-left: 5px;");
    onnxTtsLayout->addWidget(m_onnxTtsRadio);
    onnxTtsLayout->addWidget(onnxTtsDesc);
    onnxTtsLayout->addStretch();
    layout->addLayout(onnxTtsLayout);
    
    m_ttsButtonGroup->addButton(m_edgeRadio);
    m_ttsButtonGroup->addButton(m_sapiRadio);
    m_ttsButtonGroup->addButton(m_onnxTtsRadio);
    
    // 语音选择（仅 ONNX TTS）
    QHBoxLayout* voiceLayout = new QHBoxLayout();
    QLabel* voiceLabel = new QLabel("语音选择：");
    QFont voiceLabelFont("Microsoft YaHei UI", 10);
    voiceLabel->setFont(voiceLabelFont);
    voiceLabel->setStyleSheet("color: #34495e; padding-left: 20px;");
    voiceLayout->addWidget(voiceLabel);
    
    m_voiceCombo = new QComboBox();
    QFont comboFont("Microsoft YaHei UI", 9);
    m_voiceCombo->setFont(comboFont);
    m_voiceCombo->setStyleSheet(R"(
        QComboBox {
            background-color: rgba(250, 252, 255, 200);
            color: #2c3e50;
            border: 1px solid rgba(200, 210, 220, 150);
            border-radius: 6px;
            padding: 6px 10px;
            min-width: 200px;
        }
        QComboBox:hover {
            border: 1px solid rgba(100, 180, 255, 200);
        }
        QComboBox::drop-down {
            border: none;
            width: 20px;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 4px solid transparent;
            border-right: 4px solid transparent;
            border-top: 6px solid #2c3e50;
            margin-right: 5px;
        }
        QComboBox QAbstractItemView {
            background-color: rgba(250, 252, 255, 250);
            color: #2c3e50;
            selection-background-color: rgba(100, 180, 255, 150);
            border: 1px solid rgba(200, 210, 220, 150);
            border-radius: 4px;
            padding: 4px;
        }
    )");
    
    // 添加 8 种语音选项
    QMap<QString, QString> voices;
    voices["expr-voice-2-m"] = "声音 1 (男声，表现力强)";
    voices["expr-voice-2-f"] = "声音 2 (女声，表现力强)";
    voices["expr-voice-3-m"] = "声音 3 (男声，自然)";
    voices["expr-voice-3-f"] = "声音 4 (女声，自然)";
    voices["expr-voice-4-m"] = "声音 5 (男声，沉稳)";
    voices["expr-voice-4-f"] = "声音 6 (女声，温柔)";
    voices["expr-voice-5-m"] = "声音 7 (男声，年轻)";
    voices["expr-voice-5-f"] = "声音 8 (女声，活泼)";
    
    for (auto it = voices.begin(); it != voices.end(); ++it) {
        m_voiceCombo->addItem(it.value(), it.key());
    }
    
    voiceLayout->addWidget(m_voiceCombo);
    voiceLayout->addStretch();
    layout->addLayout(voiceLayout);
    
    layout->addStretch();
    
    // 按钮区域
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    // 取消按钮
    QPushButton* cancelBtn = new QPushButton("取消");
    cancelBtn->setFixedSize(100, 38);
    QFont btnFont("Microsoft YaHei UI", 10);
    cancelBtn->setFont(btnFont);
    cancelBtn->setStyleSheet(R"(
        QPushButton {
            background-color: rgba(220, 225, 230, 200);
            color: #2c3e50;
            border: 1px solid rgba(200, 210, 220, 150);
            border-radius: 8px;
            padding: 8px 16px;
            font-weight: 600;
        }
        QPushButton:hover {
            background-color: rgba(210, 215, 220, 220);
        }
        QPushButton:pressed {
            background-color: rgba(200, 205, 210, 240);
        }
    )");
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    buttonLayout->addWidget(cancelBtn);
    
    // 保存按钮
    QPushButton* saveBtn = new QPushButton("保存");
    saveBtn->setFixedSize(100, 38);
    saveBtn->setFont(btnFont);
    saveBtn->setStyleSheet(R"(
        QPushButton {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 rgba(100, 180, 255, 230),
                stop:1 rgba(80, 160, 235, 225));
            color: white;
            border: 1px solid rgba(255, 255, 255, 150);
            border-radius: 8px;
            padding: 8px 16px;
            font-weight: 600;
        }
        QPushButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 rgba(90, 170, 245, 240),
                stop:1 rgba(70, 150, 225, 235));
        }
        QPushButton:pressed {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 rgba(80, 160, 235, 250),
                stop:1 rgba(60, 140, 215, 245));
        }
    )");
    connect(saveBtn, &QPushButton::clicked, this, &SettingsDialog::saveSettings);
    buttonLayout->addWidget(saveBtn);
    
    layout->addLayout(buttonLayout);
    
    setLayout(layout);
    
    // 设置对话框样式
    setStyleSheet(R"(
        QDialog {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                stop:0 rgba(250, 252, 255, 255),
                stop:1 rgba(240, 245, 252, 255));
            border-radius: 12px;
        }
    )");
    
    // 加载当前设置
    loadSettings();
}

void SettingsDialog::loadSettings() {
    // 加载 OCR 设置
    QString ocrEngine = Config::instance().ocrEngine();
    if (ocrEngine == "onnx") {
        m_onnxRadio->setChecked(true);
    } else {
        m_windowsRadio->setChecked(true);
    }
    
    // 加载 TTS 设置
    QString ttsEngine = Config::instance().ttsEngine();
    if (ttsEngine == "edge") {
        m_edgeRadio->setChecked(true);
    } else if (ttsEngine == "windows") {
        m_sapiRadio->setChecked(true);
    } else {
        m_onnxTtsRadio->setChecked(true);
    }
    
    // 加载语音选择
    QString ttsVoice = Config::instance().ttsVoice();
    for (int i = 0; i < m_voiceCombo->count(); i++) {
        if (m_voiceCombo->itemData(i).toString() == ttsVoice) {
            m_voiceCombo->setCurrentIndex(i);
            break;
        }
    }
    
    // 更新语音选择器状态
    onTtsEngineChanged();
}

void SettingsDialog::onTtsEngineChanged() {
    // 只有选择 ONNX TTS 时才启用语音选择
    bool isOnnx = m_onnxTtsRadio->isChecked();
    m_voiceCombo->setEnabled(isOnnx);
}

void SettingsDialog::saveSettings() {
    // 保存 OCR 设置
    if (m_onnxRadio->isChecked()) {
        Config::instance().setOcrEngine("onnx");
    } else {
        Config::instance().setOcrEngine("windows");
    }
    
    // 保存 TTS 设置
    if (m_edgeRadio->isChecked()) {
        Config::instance().setTtsEngine("edge");
    } else if (m_sapiRadio->isChecked()) {
        Config::instance().setTtsEngine("windows");
    } else {
        Config::instance().setTtsEngine("onnx");
    }
    
    // 保存语音选择
    QString voiceId = m_voiceCombo->currentData().toString();
    Config::instance().setTtsVoice(voiceId);
    
    // 保存到配置文件
    Config::instance().saveUserConfig();
    
    // 发送设置变更信号
    emit settingsChanged();
    
    // 关闭对话框
    accept();
}

