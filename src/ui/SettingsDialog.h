#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QRadioButton>
#include <QButtonGroup>
#include <QComboBox>

class SettingsDialog : public QDialog {
    Q_OBJECT
    
public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    
signals:
    void settingsChanged();
    
private slots:
    void onTtsEngineChanged();
    void saveSettings();
    
private:
    void loadSettings();
    
    QButtonGroup* m_ocrButtonGroup;
    QRadioButton* m_windowsRadio;
    QRadioButton* m_onnxRadio;
    
    QButtonGroup* m_ttsButtonGroup;
    QRadioButton* m_edgeRadio;
    QRadioButton* m_sapiRadio;
    QRadioButton* m_onnxTtsRadio;
    
    QComboBox* m_voiceCombo;
};

#endif // SETTINGSDIALOG_H

