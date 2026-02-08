// =============================================================================
// AppMenu.cpp - Global application menu / active window title
// =============================================================================

#include "AppMenu.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QDebug>
#include <QFont>

// KWindowSystem for tracking active window changes.
// Works on both X11 (EWMH _NET_ACTIVE_WINDOW) and Wayland
// (plasma-window-management protocol).
#include <KWindowSystem>

// KX11Extras: X11-specific helpers for activeWindow() and KWindowInfo.
// Guarded by isPlatformX11() for Wayland safety.
#if __has_include(<KX11Extras>)
#include <KX11Extras>
#include <KWindowInfo>
#endif

namespace Union {

static constexpr int kMaxTitleLength = 60;

AppMenu::AppMenu(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_titleLabel = new QLabel(QStringLiteral("Union Desktop"), this);
    m_titleLabel->setStyleSheet(QStringLiteral(
        "color: #ffffff; font-weight: bold; font-size: 13px;"));
    layout->addWidget(m_titleLabel);

    // Connect to active window change notifications.
    // When the focused window changes, we update the title label.
#if __has_include(<KX11Extras>)
    if (KWindowSystem::isPlatformX11()) {
        connect(KX11Extras::self(), &KX11Extras::activeWindowChanged,
                this, &AppMenu::onActiveWindowChanged);

        // Also track window title changes (e.g., browser tab switch)
        connect(KX11Extras::self(), &KX11Extras::windowChanged,
                this, [this](WId, NET::Properties properties, NET::Properties2) {
                    if (properties & NET::WMName) {
                        onActiveWindowChanged();
                    }
                });
    }
#endif
}

AppMenu::~AppMenu() = default;

void AppMenu::onActiveWindowChanged()
{
#if __has_include(<KX11Extras>)
    if (!KWindowSystem::isPlatformX11()) {
        return;
    }

    const WId activeWin = KX11Extras::activeWindow();

    if (activeWin == 0) {
        // No window focused (desktop is active)
        m_titleLabel->setText(QStringLiteral("Union Desktop"));
        return;
    }

    // Query the window's name via EWMH _NET_WM_NAME property.
    // Falls back to WM_NAME (the classic X11 property) if not set.
    KWindowInfo info(activeWin, NET::WMName | NET::WMVisibleName);

    if (info.valid()) {
        QString title = info.name();
        if (title.length() > kMaxTitleLength) {
            title = title.left(kMaxTitleLength - 3) + QStringLiteral("...");
        }
        m_titleLabel->setText(title);
    } else {
        m_titleLabel->setText(QStringLiteral("Union Desktop"));
    }
#else
    // On Wayland without KX11Extras, show default branding
    m_titleLabel->setText(QStringLiteral("Union Desktop"));
#endif
}

} // namespace Union
