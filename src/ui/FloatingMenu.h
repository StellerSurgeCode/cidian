#ifndef FLOATINGMENU_H
#define FLOATINGMENU_H

#include <QWidget>
#include <QFrame>

class IconButton;
class QParallelAnimationGroup;

class FloatingMenu : public QWidget {
    Q_OBJECT
    
public:
    explicit FloatingMenu(QWidget* parent = nullptr);
    
    bool isExpanded() const { return m_isExpanded; }
    void expand();
    void collapse();
    
signals:
    void translateClicked();
    void settingsClicked();
    
private slots:
    void onTranslateClicked();
    void onSettingsClicked();
    void onCollapseFinished();
    
private:
    bool m_isExpanded;
    int m_currentHeight;
    QFrame* m_container;
    IconButton* m_translateBtn;
    IconButton* m_settingsBtn;
};

#endif // FLOATINGMENU_H

