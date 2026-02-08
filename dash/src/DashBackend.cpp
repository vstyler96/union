// =============================================================================
// DashBackend.cpp - Search backend for the Dash overlay
// =============================================================================

#include "DashBackend.h"
#include "DesktopFileParser.h"
#include "DBusUtils.h"
#include "config.h"

#include <QAction>
#include <QDebug>
#include <QFileInfo>
#include <QMimeDatabase>
#include <QProcess>

// KGlobalAccel: register Super key to toggle dash visibility
#include <KGlobalAccel>

// Baloo: optional file search (when -Denable_file_search=true)
#if HAVE_BALOO
#include <Baloo/Query>
#include <Baloo/ResultIterator>
#endif

namespace Union {

DashBackend::DashBackend(QObject *parent)
    : QAbstractListModel(parent)
{
    // Create the desktop file parser (scans /usr/share/applications/)
    m_parser = new DesktopFileParser(this);

    registerShortcuts();
}

DashBackend::~DashBackend() = default;

void DashBackend::registerShortcuts()
{
    // Register Super key (bare Meta press-and-release) to toggle the dash.
    // KGlobalAccel handles the modifier-only subtlety: a "tap" (press+release
    // without combining with another key) triggers the action, but Super+1
    // or Super+W do not trigger it.
    auto *toggleAction = new QAction(this);
    toggleAction->setObjectName(QStringLiteral("ToggleDash"));
    toggleAction->setText(QStringLiteral("Toggle the Dash search overlay"));
    toggleAction->setProperty("componentName", QStringLiteral("union-dash"));
    toggleAction->setProperty("componentDisplayName", QStringLiteral("Union Dash"));

    KGlobalAccel::setGlobalShortcut(
        toggleAction,
        QList<QKeySequence>{QKeySequence(Qt::Key_Meta)});

    connect(toggleAction, &QAction::triggered, this, &DashBackend::toggle);

    qDebug() << "Dash: Registered Super key global shortcut";
}

int DashBackend::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return static_cast<int>(m_results.size());
}

QVariant DashBackend::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_results.size())
        return {};

    const auto &result = m_results[index.row()];
    switch (role) {
    case ResultNameRole: return result.name;
    case ResultIconRole: return result.icon;
    case ResultTypeRole: return result.type;
    case ResultPathRole: return result.path;
    default:             return {};
    }
}

QHash<int, QByteArray> DashBackend::roleNames() const
{
    return {
        {ResultNameRole, "resultName"},
        {ResultIconRole, "resultIcon"},
        {ResultTypeRole, "resultType"},
        {ResultPathRole, "resultPath"},
    };
}

QString DashBackend::searchQuery() const
{
    return m_searchQuery;
}

void DashBackend::setSearchQuery(const QString &query)
{
    if (m_searchQuery != query) {
        m_searchQuery = query;
        Q_EMIT searchQueryChanged();
        performSearch();
    }
}

bool DashBackend::isVisible() const
{
    return m_visible;
}

void DashBackend::setVisible(bool visible)
{
    if (m_visible != visible) {
        m_visible = visible;
        Q_EMIT visibleChanged();
        if (!visible) {
            // Clear search when hiding so it's fresh next time
            setSearchQuery(QString());
        }
    }
}

void DashBackend::toggle()
{
    qDebug() << "Dash: toggle requested, currently" << (m_visible ? "visible" : "hidden");
    setVisible(!m_visible);
}

void DashBackend::activateResult(int index)
{
    if (index < 0 || index >= m_results.size()) return;

    const auto &result = m_results[index];
    qDebug() << "Dash: activating" << result.name << "(" << result.type << ")";

    if (result.type == QStringLiteral("app")) {
        // Launch the application using its Exec command
        if (!result.exec.isEmpty()) {
            launchCommand(result.exec);
        }
    } else if (result.type == QStringLiteral("file")) {
        // Open the file with the default application via xdg-open
        QProcess::startDetached(QStringLiteral("xdg-open"), {result.path});
    }

    // Hide the dash after launching
    setVisible(false);
}

void DashBackend::performSearch()
{
    beginResetModel();
    m_results.clear();

    if (!m_searchQuery.isEmpty()) {
        // Search installed applications using DesktopFileParser's ranked search.
        // Results are sorted by match quality (prefix > substring > keyword).
        const auto apps = m_parser->search(m_searchQuery);

        for (const auto &app : apps) {
            SearchResult result;
            result.name = app.name;
            result.icon = app.icon;
            result.type = QStringLiteral("app");
            result.path = app.id;
            result.exec = app.exec;
            m_results.append(result);
        }

        // Optionally search files via Baloo
#if HAVE_BALOO
        Baloo::Query balooQuery;
        balooQuery.setSearchString(m_searchQuery);
        balooQuery.setLimit(20);

        Baloo::ResultIterator it = balooQuery.exec();
        QMimeDatabase mimeDb;

        while (it.next()) {
            const QString filePath = it.filePath();
            QFileInfo fileInfo(filePath);
            const QString mimeIcon = mimeDb.mimeTypeForFile(fileInfo).iconName();

            SearchResult result;
            result.name = fileInfo.fileName();
            result.icon = mimeIcon;
            result.type = QStringLiteral("file");
            result.path = filePath;
            m_results.append(result);
        }
#endif

        qDebug() << "Dash: found" << m_results.size() << "results for"
                 << m_searchQuery;
    }

    endResetModel();
}

void DashBackend::launchCommand(const QString &exec)
{
    if (exec.isEmpty()) return;

    QStringList parts = QProcess::splitCommand(exec);
    if (parts.isEmpty()) return;

    const QString program = parts.takeFirst();
    bool started = QProcess::startDetached(program, parts);
    if (!started) {
        qWarning() << "Dash: Failed to start" << exec;
    }
}

} // namespace Union
