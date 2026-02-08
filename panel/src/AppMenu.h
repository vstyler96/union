// =============================================================================
// AppMenu.h - Global application menu in the panel
// =============================================================================
//
// Shows the focused window's application name/title in the panel, similar to
// Unity 10.10 and macOS global menu behavior.
//
// Uses KWindowSystem to track active window changes on both X11 and Wayland:
//   - X11: uses _NET_ACTIVE_WINDOW EWMH property + KWindowInfo
//   - Wayland: uses plasma-window-management protocol
//
// Future: full global menu via com.canonical.AppMenu.Registrar D-Bus interface
// and libdbusmenu-qt6 for showing actual menu bar entries on hover.
// =============================================================================

#ifndef UNION_APP_MENU_H
#define UNION_APP_MENU_H

#include <QWidget>
#include <QLabel>

namespace Union {

class AppMenu : public QWidget {
    Q_OBJECT

public:
    explicit AppMenu(QWidget *parent = nullptr);
    ~AppMenu() override;

public Q_SLOTS:
    // Called when the active window changes. Updates the displayed title.
    void onActiveWindowChanged();

private:
    QLabel *m_titleLabel = nullptr;
};

} // namespace Union

#endif // UNION_APP_MENU_H
