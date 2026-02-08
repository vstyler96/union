// =============================================================================
// LauncherBackend.h - C++ backend model for the QML Launcher sidebar
// =============================================================================
//
// Provides a QAbstractListModel of launcher items (pinned + running apps)
// to the QML frontend. Handles:
//   - Loading pinned apps from config or defaults
//   - Launching applications via .desktop Exec lines
//   - Pin/unpin with config persistence
//   - Quicklist action retrieval from .desktop Actions= field
//   - KGlobalAccel shortcuts: Super+[1-9] to launch app at position N
//
// Roles exposed to QML:
//   name, iconName, desktopFile, isRunning, isPinned
// =============================================================================

#ifndef UNION_LAUNCHER_BACKEND_H
#define UNION_LAUNCHER_BACKEND_H

#include <QObject>
#include <QAbstractListModel>
#include <QStringList>
#include <QList>

class QAction;

namespace Union {

class DesktopFileParser;

class LauncherBackend : public QAbstractListModel {
    Q_OBJECT

    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        IconNameRole,
        DesktopFileRole,
        IsRunningRole,
        IsPinnedRole,
    };

    explicit LauncherBackend(QObject *parent = nullptr);
    ~LauncherBackend() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Launch the application at the given index
    Q_INVOKABLE void launchApp(int index);

    // Toggle pin state for the app at the given index
    Q_INVOKABLE void togglePin(int index);

    // D-Bus callable: activate item at position N (for Super+N shortcuts)
    Q_INVOKABLE void activateItem(int index);

    // Get quicklist action names for the app at index (callable from QML)
    Q_INVOKABLE QStringList getActions(int index) const;

    // Execute a quicklist action by name
    Q_INVOKABLE void executeAction(int index, const QString &actionName);

Q_SIGNALS:
    void countChanged();

private:
    struct LauncherItem {
        QString name;
        QString iconName;
        QString desktopFile;  // Desktop file ID (e.g., "firefox.desktop")
        QString exec;         // Resolved exec command
        bool isRunning = false;
        bool isPinned = true;
        QStringList actionNames; // Quicklist display names
        QStringList actionExecs; // Corresponding exec commands
    };

    void loadPinnedApps();
    void savePinnedApps();
    void registerShortcuts();
    void launchCommand(const QString &exec);

    QList<LauncherItem> m_items;
    DesktopFileParser *m_parser = nullptr;
};

} // namespace Union

#endif // UNION_LAUNCHER_BACKEND_H
