// =============================================================================
// UnionPanel.cpp - Main panel widget
// =============================================================================

#include "UnionPanel.h"
#include "AppMenu.h"
#include "Indicators.h"
#include "Clock.h"
#include "config.h"

#include <ThemeManager.h>

#include <QApplication>
#include <QHBoxLayout>
#include <QPainter>
#include <QScreen>
#include <QDebug>

// KDE Frameworks: KWindowSystem
// Used to set NET::Dock window type, reserve screen strut space, and
// pin the panel to all virtual desktops. On X11, this wraps EWMH atoms;
// on Wayland, it uses layer-shell protocols.
#include <KWindowSystem>

// KX11Extras provides X11-specific calls for window type, struts, and
// desktop pinning. Guarded by isPlatformX11() for Wayland safety.
#if __has_include(<KX11Extras>)
#include <KX11Extras>
#endif

namespace Union {

UnionPanel::UnionPanel(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("UnionPanel"));

    // Frameless: no title bar or window decorations
    // WindowStaysOnTopHint: panel should always be visible
    // Tool: don't show in taskbar (before we set NET::Dock)
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);

    // Enable translucent background so our paintEvent can draw
    // the semi-transparent Unity-style panel background
    setAttribute(Qt::WA_TranslucentBackground);

    setFixedHeight(PanelHeight);

    // Create the shared theme manager
    m_theme = new ThemeManager(this);

    setupLayout();
    setupAsPanel();
    applyTheme();

    // Re-apply theme dynamically when settings change
    connect(m_theme, &ThemeManager::themeChanged, this, &UnionPanel::applyTheme);

    // Reposition panel when screen geometry changes (resolution, monitor plug)
    connect(QApplication::primaryScreen(), &QScreen::geometryChanged,
            this, [this]() { setupAsPanel(); });
}

UnionPanel::~UnionPanel() = default;

void UnionPanel::setupLayout()
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(8, 0, 8, 0);
    m_layout->setSpacing(8);

    // Left side: Application menu / active window title
    m_appMenu = new AppMenu(this);
    m_layout->addWidget(m_appMenu);

    // Center: flexible spacer pushes indicators and clock to the right
    m_layout->addStretch();

    // Right side: system indicators (sound, network, battery)
    m_indicators = new Indicators(this);
    m_layout->addWidget(m_indicators);

    // Far right: clock and date
    m_clock = new Clock(this);
    m_layout->addWidget(m_clock);
}

void UnionPanel::setupAsPanel()
{
    QScreen *screen = QApplication::primaryScreen();
    if (!screen) {
        qWarning() << "UnionPanel: No primary screen found";
        return;
    }

    const QRect geo = screen->geometry();

    // Position: top-left corner of primary screen, spanning full width
    setGeometry(geo.x(), geo.y(), geo.width(), PanelHeight);

    // On X11, set the window type to Dock so KWin treats this as a panel:
    //   - No taskbar entry or window list presence
    //   - Stays on all virtual desktops
    //   - No focus stealing
    //   - Compositor renders above normal windows
    //   - KWin respects our strut reservation
#if __has_include(<KX11Extras>)
    if (KWindowSystem::isPlatformX11()) {
        KX11Extras::setType(winId(), NET::Dock);
        KX11Extras::setOnAllDesktops(winId(), true);

        // Reserve screen space at the top so maximized windows stop
        // below our panel instead of going behind it.
        // Uses _NET_WM_STRUT_PARTIAL EWMH atom.
        NETExtendedStrut strut;
        strut.top_width = PanelHeight;
        strut.top_start = geo.x();
        strut.top_end = geo.x() + geo.width() - 1;
        KX11Extras::setExtendedStrut(
            winId(),
            strut.left_width, strut.left_start, strut.left_end,
            strut.right_width, strut.right_start, strut.right_end,
            strut.top_width, strut.top_start, strut.top_end,
            strut.bottom_width, strut.bottom_start, strut.bottom_end);
    }
#endif

    qDebug() << "UnionPanel: positioned at" << geometry()
             << "on screen" << screen->name();
}

void UnionPanel::applyTheme()
{
    setStyleSheet(m_theme->panelStyleSheet());
    update();
}

void UnionPanel::refreshActiveWindow()
{
    if (m_appMenu) {
        m_appMenu->onActiveWindowChanged();
    }
}

void UnionPanel::paintEvent(QPaintEvent * /*event*/)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw the semi-transparent panel background using theme colors.
    // We paint manually because WA_TranslucentBackground bypasses QSS
    // background rendering on some compositors.
    const QColor bg = m_theme->panelColor();
    const int alpha = static_cast<int>(m_theme->panelOpacity() * 255);
    painter.fillRect(rect(), QColor(bg.red(), bg.green(), bg.blue(), alpha));

    // Subtle bottom border for visual separation from the desktop
    painter.setPen(QColor(0, 0, 0, 80));
    painter.drawLine(0, height() - 1, width(), height() - 1);
}

} // namespace Union
