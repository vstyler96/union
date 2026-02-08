// =============================================================================
// DBusUtils.h - D-Bus utility functions for inter-component communication
// =============================================================================
//
// Union Desktop components (panel, launcher, dash) run as separate processes
// for crash isolation. They communicate via the D-Bus session bus.
//
// D-Bus service names:
//   org.union.Panel     - The top panel
//   org.union.Launcher  - The left sidebar
//   org.union.Dash      - The search overlay
//
// Each component registers its service name at startup so other components
// can discover it and call methods or subscribe to signals.
// =============================================================================

#ifndef UNION_DBUS_UTILS_H
#define UNION_DBUS_UTILS_H

#include <QObject>
#include <QString>
#include <QDBusConnection>

namespace Union {

// Well-known D-Bus names and paths for Union components.
// Centralized here so all components use consistent names.
namespace DBusNames {
    constexpr const char *PanelService      = "org.union.Panel";
    constexpr const char *LauncherService   = "org.union.Launcher";
    constexpr const char *DashService       = "org.union.Dash";

    constexpr const char *PanelPath         = "/org/union/Panel";
    constexpr const char *LauncherPath      = "/org/union/Launcher";
    constexpr const char *DashPath          = "/org/union/Dash";

    constexpr const char *PanelInterface    = "org.union.Panel";
    constexpr const char *LauncherInterface = "org.union.Launcher";
    constexpr const char *DashInterface     = "org.union.Dash";
}

// Provides helper functions for registering and communicating between
// Union Desktop components via D-Bus.
class DBusUtils : public QObject {
    Q_OBJECT

public:
    // Legacy constants kept for backward compatibility with existing code
    static constexpr const char *PanelService    = "org.union.Panel";
    static constexpr const char *LauncherService = "org.union.Launcher";
    static constexpr const char *DashService     = "org.union.Dash";

    explicit DBusUtils(QObject *parent = nullptr);
    ~DBusUtils() override;

    // Register this component's D-Bus service name on the session bus.
    // Returns true on success. Fails if another instance already owns the name.
    static bool registerService(const QString &serviceName);

    // Register a QObject at a D-Bus path so other components can call its
    // Q_INVOKABLE methods and subscribe to its signals over D-Bus.
    static bool registerObject(const QString &path, QObject *object);

    // Check if a Union component is currently running
    static bool isServiceRunning(const QString &serviceName);

    // Convenience accessor for the session bus connection
    static QDBusConnection sessionBus();

    // --- Cross-component method calls ---

    // Tell the Dash component to toggle its visibility
    static void sendToggleDash();

    // Tell the Launcher to activate (launch) the app at a given position.
    // Used by Super+N keyboard shortcuts.
    static void sendActivateLauncherItem(int index);

    // Broadcast that an app was launched, so all components can update state
    static void sendAppLaunched(const QString &desktopId);

private:
    Q_DISABLE_COPY(DBusUtils)
};

} // namespace Union

#endif // UNION_DBUS_UTILS_H
