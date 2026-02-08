// =============================================================================
// LauncherBackend.cpp - C++ backend model for the QML Launcher sidebar
// =============================================================================

#include "LauncherBackend.h"
#include "DesktopFileParser.h"
#include "DBusUtils.h"

#include <QAction>
#include <QDir>
#include <QProcess>
#include <QSettings>
#include <QStandardPaths>
#include <QDebug>

// KGlobalAccel for system-wide keyboard shortcuts (Super+N, Alt+F1).
// These work even when the launcher doesn't have focus because KGlobalAccel
// intercepts keys at the compositor level via D-Bus to KWin.
#include <KGlobalAccel>

namespace Union {

// Default pinned apps matching the classic Unity 10.10 launcher.
// Used when no user config exists yet.
static const QStringList kDefaultPinnedApps = {
    QStringLiteral("org.kde.dolphin.desktop"),
    QStringLiteral("firefox.desktop"),
    QStringLiteral("org.kde.konsole.desktop"),
    QStringLiteral("systemsettings.desktop"),
};

// Fallback names/icons if .desktop files aren't found on this system
static const QList<QPair<QString, QString>> kFallbackApps = {
    {QStringLiteral("Files"),    QStringLiteral("system-file-manager")},
    {QStringLiteral("Firefox"),  QStringLiteral("firefox")},
    {QStringLiteral("Terminal"), QStringLiteral("utilities-terminal")},
    {QStringLiteral("Settings"), QStringLiteral("preferences-system")},
};

LauncherBackend::LauncherBackend(QObject *parent)
    : QAbstractListModel(parent)
{
    // Create the desktop file parser to resolve app metadata
    m_parser = new DesktopFileParser(this);

    loadPinnedApps();
    registerShortcuts();
}

LauncherBackend::~LauncherBackend()
{
    savePinnedApps();
}

void LauncherBackend::loadPinnedApps()
{
    beginResetModel();
    m_items.clear();

    // Try loading from user config
    const QString configDir = QStandardPaths::writableLocation(
        QStandardPaths::ConfigLocation) + QStringLiteral("/union");
    const QString configFile = configDir + QStringLiteral("/launcher.conf");

    QStringList pinnedIds;
    if (QFile::exists(configFile)) {
        QSettings settings(configFile, QSettings::IniFormat);
        settings.beginGroup(QStringLiteral("Launcher"));
        pinnedIds = settings.value(QStringLiteral("PinnedApps")).toStringList();
        settings.endGroup();
    }

    // Fall back to defaults if no config
    if (pinnedIds.isEmpty()) {
        pinnedIds = kDefaultPinnedApps;
    }

    // Resolve each desktop file ID to full metadata
    int fallbackIdx = 0;
    for (const QString &id : pinnedIds) {
        LauncherItem item;
        item.desktopFile = id;
        item.isPinned = true;

        DesktopEntry entry = m_parser->entryById(id);
        if (!entry.name.isEmpty()) {
            item.name = entry.name;
            item.iconName = entry.icon;
            item.exec = entry.exec;

            // Populate quicklist actions from .desktop Actions= field
            for (const auto &action : entry.desktopActions) {
                item.actionNames.append(action.name);
                item.actionExecs.append(action.exec);
            }
        } else {
            // .desktop file not found - use fallback
            if (fallbackIdx < kFallbackApps.size()) {
                item.name = kFallbackApps[fallbackIdx].first;
                item.iconName = kFallbackApps[fallbackIdx].second;
            } else {
                item.name = id;
                item.iconName = QStringLiteral("application-x-executable");
            }
            fallbackIdx++;
        }

        m_items.append(item);
    }

    endResetModel();
    Q_EMIT countChanged();
    qDebug() << "Launcher: loaded" << m_items.size() << "pinned apps";
}

void LauncherBackend::savePinnedApps()
{
    const QString configDir = QStandardPaths::writableLocation(
        QStandardPaths::ConfigLocation) + QStringLiteral("/union");
    QDir().mkpath(configDir);

    QSettings settings(configDir + QStringLiteral("/launcher.conf"),
                       QSettings::IniFormat);
    settings.beginGroup(QStringLiteral("Launcher"));

    QStringList pinnedIds;
    for (const auto &item : m_items) {
        if (item.isPinned) {
            pinnedIds.append(item.desktopFile);
        }
    }
    settings.setValue(QStringLiteral("PinnedApps"), pinnedIds);
    settings.endGroup();
}

void LauncherBackend::registerShortcuts()
{
    // Super+[1-9]: launch/focus app at position N
    for (int i = 1; i <= 9; ++i) {
        auto *action = new QAction(this);
        action->setObjectName(QStringLiteral("LaunchApp%1").arg(i));
        action->setText(QStringLiteral("Launch application %1").arg(i));
        action->setProperty("componentName", QStringLiteral("union-launcher"));
        action->setProperty("componentDisplayName", QStringLiteral("Union Launcher"));

        KGlobalAccel::setGlobalShortcut(
            action,
            QList<QKeySequence>{QKeySequence(
                Qt::MetaModifier | static_cast<Qt::Key>(Qt::Key_1 + i - 1))});

        const int index = i - 1;
        connect(action, &QAction::triggered, this, [this, index]() {
            qDebug() << "Launcher: Super+" << (index + 1) << "triggered";
            launchApp(index);
        });
    }

    // Alt+F1: focus the launcher for keyboard navigation
    auto *focusAction = new QAction(this);
    focusAction->setObjectName(QStringLiteral("FocusLauncher"));
    focusAction->setText(QStringLiteral("Focus the launcher sidebar"));
    focusAction->setProperty("componentName", QStringLiteral("union-launcher"));
    focusAction->setProperty("componentDisplayName", QStringLiteral("Union Launcher"));

    KGlobalAccel::setGlobalShortcut(
        focusAction,
        QList<QKeySequence>{QKeySequence(Qt::AltModifier | Qt::Key_F1)});

    connect(focusAction, &QAction::triggered, this, []() {
        qDebug() << "Launcher: Alt+F1 triggered (focus launcher)";
    });

    qDebug() << "Launcher: Registered global shortcuts (Super+1-9, Alt+F1)";
}

int LauncherBackend::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return static_cast<int>(m_items.size());
}

QVariant LauncherBackend::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_items.size())
        return {};

    const auto &item = m_items[index.row()];
    switch (role) {
    case NameRole:        return item.name;
    case IconNameRole:    return item.iconName;
    case DesktopFileRole: return item.desktopFile;
    case IsRunningRole:   return item.isRunning;
    case IsPinnedRole:    return item.isPinned;
    default:              return {};
    }
}

QHash<int, QByteArray> LauncherBackend::roleNames() const
{
    return {
        {NameRole,        "name"},
        {IconNameRole,    "iconName"},
        {DesktopFileRole, "desktopFile"},
        {IsRunningRole,   "isRunning"},
        {IsPinnedRole,    "isPinned"},
    };
}

void LauncherBackend::launchApp(int index)
{
    if (index < 0 || index >= m_items.size()) return;

    const auto &item = m_items[index];
    qDebug() << "Launcher: launching" << item.name;

    if (!item.exec.isEmpty()) {
        launchCommand(item.exec);
        DBusUtils::sendAppLaunched(item.desktopFile);
    } else {
        qWarning() << "Launcher: No exec command for" << item.name;
    }
}

void LauncherBackend::togglePin(int index)
{
    if (index < 0 || index >= m_items.size()) return;

    m_items[index].isPinned = !m_items[index].isPinned;
    Q_EMIT dataChanged(createIndex(index, 0), createIndex(index, 0), {IsPinnedRole});
    savePinnedApps();
}

void LauncherBackend::activateItem(int index)
{
    launchApp(index);
}

QStringList LauncherBackend::getActions(int index) const
{
    if (index < 0 || index >= m_items.size()) return {};
    return m_items[index].actionNames;
}

void LauncherBackend::executeAction(int index, const QString &actionName)
{
    if (index < 0 || index >= m_items.size()) return;

    const auto &item = m_items[index];
    const int actionIdx = item.actionNames.indexOf(actionName);
    if (actionIdx >= 0 && actionIdx < item.actionExecs.size()) {
        qDebug() << "Launcher: executing action" << actionName << "for" << item.name;
        launchCommand(item.actionExecs[actionIdx]);
    }
}

void LauncherBackend::launchCommand(const QString &exec)
{
    if (exec.isEmpty()) return;

    // Split the command respecting shell quoting rules
    QStringList parts = QProcess::splitCommand(exec);
    if (parts.isEmpty()) return;

    const QString program = parts.takeFirst();
    bool started = QProcess::startDetached(program, parts);
    if (!started) {
        qWarning() << "Launcher: Failed to start" << exec;
    }
}

} // namespace Union
