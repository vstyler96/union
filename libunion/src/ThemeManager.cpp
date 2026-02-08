// =============================================================================
// ThemeManager.cpp - Theme and styling management for Union Desktop
// =============================================================================

#include "ThemeManager.h"

#include <QDir>
#include <QSettings>
#include <QStandardPaths>

namespace Union {

// Unity 10.10 default palette
static const QColor kDefaultAccent(0xE9, 0x54, 0x20);  // Ubuntu orange
static const QColor kPanelDark(0x2C, 0x2C, 0x2C);      // Dark charcoal
static const QColor kPanelLight(0xF0, 0xF0, 0xF0);     // Light grey
static const QColor kTextDark(0xFF, 0xFF, 0xFF);        // White on dark
static const QColor kTextLight(0x33, 0x33, 0x33);       // Dark on light
static constexpr qreal kDefaultPanelOpacity = 0.9;

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
    , m_darkMode(true)                // Unity 10.10 was dark by default
    , m_accentColor(kDefaultAccent)
    , m_panelOpacity(kDefaultPanelOpacity)
{
    loadSettings();
}

ThemeManager::~ThemeManager()
{
    saveSettings();
}

bool ThemeManager::isDarkMode() const
{
    return m_darkMode;
}

void ThemeManager::setDarkMode(bool dark)
{
    if (m_darkMode != dark) {
        m_darkMode = dark;
        Q_EMIT themeChanged();
    }
}

QColor ThemeManager::accentColor() const
{
    return m_accentColor;
}

void ThemeManager::setAccentColor(const QColor &color)
{
    if (m_accentColor != color) {
        m_accentColor = color;
        Q_EMIT themeChanged();
    }
}

QColor ThemeManager::panelColor() const
{
    return m_darkMode ? kPanelDark : kPanelLight;
}

QColor ThemeManager::textColor() const
{
    return m_darkMode ? kTextDark : kTextLight;
}

QColor ThemeManager::hoverColor() const
{
    // Semi-transparent overlay for hover states
    return m_darkMode ? QColor(255, 255, 255, 40) : QColor(0, 0, 0, 20);
}

qreal ThemeManager::panelOpacity() const
{
    return m_panelOpacity;
}

void ThemeManager::setPanelOpacity(qreal opacity)
{
    opacity = qBound(0.0, opacity, 1.0);
    if (!qFuzzyCompare(m_panelOpacity, opacity)) {
        m_panelOpacity = opacity;
        Q_EMIT themeChanged();
    }
}

QString ThemeManager::panelStyleSheet() const
{
    const QColor bg = panelColor();
    const QColor text = textColor();
    const QColor hover = hoverColor();
    const int bgAlpha = static_cast<int>(m_panelOpacity * 255);

    // QSS that recreates the Unity 10.10 panel appearance:
    // Dark semi-transparent background, white text, subtle bottom shadow
    return QStringLiteral(
        "QWidget#UnionPanel {"
        "  background-color: rgba(%1, %2, %3, %4);"
        "  border-bottom: 1px solid rgba(0, 0, 0, 80);"
        "}"
        "QLabel {"
        "  color: rgb(%5, %6, %7);"
        "  font-family: 'Ubuntu', 'Noto Sans', sans-serif;"
        "  font-size: 12px;"
        "}"
        "QPushButton {"
        "  background: transparent;"
        "  color: rgb(%5, %6, %7);"
        "  border: none;"
        "  padding: 2px 8px;"
        "  font-family: 'Ubuntu', 'Noto Sans', sans-serif;"
        "  font-size: 12px;"
        "}"
        "QPushButton:hover {"
        "  background-color: rgba(%8, %9, %10, %11);"
        "  border-radius: 3px;"
        "}"
        "QPushButton:pressed {"
        "  background-color: rgba(%12, %13, %14, 100);"
        "}"
    )
    .arg(bg.red()).arg(bg.green()).arg(bg.blue()).arg(bgAlpha)
    .arg(text.red()).arg(text.green()).arg(text.blue())
    .arg(hover.red()).arg(hover.green()).arg(hover.blue()).arg(hover.alpha())
    .arg(m_accentColor.red()).arg(m_accentColor.green()).arg(m_accentColor.blue());
}

QString ThemeManager::indicatorStyleSheet() const
{
    const QColor text = textColor();
    const QColor hover = hoverColor();

    return QStringLiteral(
        "QPushButton {"
        "  background: transparent;"
        "  color: rgb(%1, %2, %3);"
        "  border: none;"
        "  padding: 2px 6px;"
        "  font-size: 11px;"
        "}"
        "QPushButton:hover {"
        "  background-color: rgba(%4, %5, %6, %7);"
        "  border-radius: 3px;"
        "}"
    )
    .arg(text.red()).arg(text.green()).arg(text.blue())
    .arg(hover.red()).arg(hover.green()).arg(hover.blue()).arg(hover.alpha());
}

void ThemeManager::loadSettings()
{
    const QString configDir = QStandardPaths::writableLocation(
        QStandardPaths::ConfigLocation) + QStringLiteral("/union");

    const QString configFile = configDir + QStringLiteral("/theme.conf");
    if (!QFile::exists(configFile)) {
        return; // Use defaults
    }

    QSettings settings(configFile, QSettings::IniFormat);
    settings.beginGroup(QStringLiteral("Theme"));

    m_darkMode = settings.value(QStringLiteral("DarkMode"), true).toBool();
    m_panelOpacity = settings.value(QStringLiteral("PanelOpacity"),
                                     kDefaultPanelOpacity).toDouble();

    const QString accentStr = settings.value(QStringLiteral("AccentColor")).toString();
    if (!accentStr.isEmpty() && QColor::isValidColorName(accentStr)) {
        m_accentColor = QColor::fromString(accentStr);
    }

    settings.endGroup();
}

void ThemeManager::saveSettings()
{
    const QString configDir = QStandardPaths::writableLocation(
        QStandardPaths::ConfigLocation) + QStringLiteral("/union");
    QDir().mkpath(configDir);

    QSettings settings(configDir + QStringLiteral("/theme.conf"),
                       QSettings::IniFormat);

    settings.beginGroup(QStringLiteral("Theme"));
    settings.setValue(QStringLiteral("DarkMode"), m_darkMode);
    settings.setValue(QStringLiteral("PanelOpacity"), m_panelOpacity);
    settings.setValue(QStringLiteral("AccentColor"), m_accentColor.name());
    settings.endGroup();
}

} // namespace Union
