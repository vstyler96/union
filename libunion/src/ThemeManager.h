// =============================================================================
// ThemeManager.h - Theme and styling management for Union Desktop
// =============================================================================
//
// Manages visual appearance of Union Desktop components:
//   - Dark/light mode detection and switching
//   - Accent color management (default: Ubuntu orange #E95420)
//   - Panel transparency settings
//   - QSS stylesheet generation for widget-based components (panel)
//   - Color palette exposed as Q_PROPERTY for QML components (launcher, dash)
//   - Settings persistence to ~/.config/union/theme.conf
//
// The Unity 10.10 aesthetic uses a dark panel with slight transparency
// and orange accent colors. This manager provides those defaults.
// =============================================================================

#ifndef UNION_THEME_MANAGER_H
#define UNION_THEME_MANAGER_H

#include <QObject>
#include <QColor>
#include <QString>

namespace Union {

class ThemeManager : public QObject {
    Q_OBJECT

    // Properties exposed to QML for live data binding
    Q_PROPERTY(bool darkMode READ isDarkMode WRITE setDarkMode NOTIFY themeChanged)
    Q_PROPERTY(QColor accentColor READ accentColor WRITE setAccentColor NOTIFY themeChanged)
    Q_PROPERTY(QColor panelColor READ panelColor NOTIFY themeChanged)
    Q_PROPERTY(QColor textColor READ textColor NOTIFY themeChanged)
    Q_PROPERTY(QColor hoverColor READ hoverColor NOTIFY themeChanged)
    Q_PROPERTY(qreal panelOpacity READ panelOpacity WRITE setPanelOpacity NOTIFY themeChanged)

public:
    explicit ThemeManager(QObject *parent = nullptr);
    ~ThemeManager() override;

    // --- Dark/light mode ---
    bool isDarkMode() const;
    void setDarkMode(bool dark);

    // --- Accent color ---
    // Default: Unity orange (#E95420)
    QColor accentColor() const;
    void setAccentColor(const QColor &color);

    // --- Derived colors ---
    // Panel background (dark charcoal in dark mode, light grey in light mode)
    QColor panelColor() const;
    // Primary text color (white on dark, dark on light)
    QColor textColor() const;
    // Hover highlight for interactive elements
    QColor hoverColor() const;

    // --- Panel opacity ---
    // 0.0 = fully transparent, 1.0 = opaque. Default 0.9 for Unity look.
    qreal panelOpacity() const;
    void setPanelOpacity(qreal opacity);

    // --- Stylesheet generation ---
    // Generate a complete QSS stylesheet for the panel widget
    QString panelStyleSheet() const;
    // Generate QSS for indicator buttons specifically
    QString indicatorStyleSheet() const;

    // Load/save settings from/to disk
    void loadSettings();
    void saveSettings();

Q_SIGNALS:
    void themeChanged();

private:
    bool m_darkMode;
    QColor m_accentColor;
    qreal m_panelOpacity;
};

} // namespace Union

#endif // UNION_THEME_MANAGER_H
