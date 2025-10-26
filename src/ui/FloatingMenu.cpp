#include "FloatingMenu.h"
#include "Components.h"
#include "Styles.h"
#include <QVBoxLayout>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QGraphicsDropShadowEffect>

FloatingMenu::FloatingMenu(QWidget* parent)
    : QWidget(parent)
    , m_isExpanded(false)
    , m_currentHeight(0)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(60, 0);
    
    m_container = new QFrame(this);
    m_container->setStyleSheet(Styles::menuContainer());
    
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(30);
    shadow->setColor(QColor(100, 120, 140, 50));
    shadow->setOffset(0, 8);
    m_container->setGraphicsEffect(shadow);
    
    QVBoxLayout* layout = new QVBoxLayout(m_container);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(4);
    
    m_translateBtn = new IconButton("translate");
    connect(m_translateBtn, &QPushButton::clicked, this, &FloatingMenu::onTranslateClicked);
    layout->addWidget(m_translateBtn);
    
    m_settingsBtn = new IconButton("settings");
    connect(m_settingsBtn, &QPushButton::clicked, this, &FloatingMenu::onSettingsClicked);
    layout->addWidget(m_settingsBtn);
    
    m_container->setLayout(layout);
    
    QVBoxLayout* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(m_container);
    setLayout(outerLayout);
}

void FloatingMenu::expand() {
    if (m_isExpanded) return;
    
    m_isExpanded = true;
    show();
    raise();
    
    setFixedSize(60, 0);
    setWindowOpacity(0);
    
    QPropertyAnimation* heightAnim = new QPropertyAnimation(this, "maximumHeight");
    heightAnim->setDuration(350);
    heightAnim->setStartValue(0);
    heightAnim->setEndValue(108);
    heightAnim->setEasingCurve(QEasingCurve::OutCubic);
    connect(heightAnim, &QPropertyAnimation::valueChanged, this, [this](const QVariant& value) {
        setFixedHeight(value.toInt());
    });
    
    QPropertyAnimation* opacityAnim = new QPropertyAnimation(this, "windowOpacity");
    opacityAnim->setDuration(350);
    opacityAnim->setStartValue(0.0);
    opacityAnim->setEndValue(1.0);
    opacityAnim->setEasingCurve(QEasingCurve::OutCubic);
    
    QParallelAnimationGroup* group = new QParallelAnimationGroup();
    group->addAnimation(heightAnim);
    group->addAnimation(opacityAnim);
    group->start(QAbstractAnimation::DeleteWhenStopped);
}

void FloatingMenu::collapse() {
    if (!m_isExpanded) return;
    
    m_isExpanded = false;
    
    QPropertyAnimation* opacityAnim = new QPropertyAnimation(this, "windowOpacity");
    opacityAnim->setDuration(200);
    opacityAnim->setStartValue(1.0);
    opacityAnim->setEndValue(0.0);
    opacityAnim->setEasingCurve(QEasingCurve::InCubic);
    
    connect(opacityAnim, &QPropertyAnimation::finished, this, &FloatingMenu::onCollapseFinished);
    opacityAnim->start(QAbstractAnimation::DeleteWhenStopped);
}

void FloatingMenu::onCollapseFinished() {
    hide();
    setFixedSize(60, 0);
}

void FloatingMenu::onTranslateClicked() {
    emit translateClicked();
    collapse();
}

void FloatingMenu::onSettingsClicked() {
    emit settingsClicked();
    collapse();
}

