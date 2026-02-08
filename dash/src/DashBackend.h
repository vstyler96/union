// =============================================================================
// DashBackend.h - Search backend for the Dash overlay
// =============================================================================
//
// Receives search queries from QML, performs ranked matching against
// installed applications (via DesktopFileParser::search()), and provides
// results as a list model to the QML results grid.
//
// D-Bus interface:
//   toggle() - show/hide the Dash (called by Super key handler)
//
// KGlobalAccel: registers Super key to toggle dash visibility.
// Baloo: optional file search when -Denable_file_search=true.
//
// Roles exposed to QML:
//   resultName, resultIcon, resultType, resultPath
// =============================================================================

#ifndef UNION_DASH_BACKEND_H
#define UNION_DASH_BACKEND_H

#include <QObject>
#include <QString>
#include <QAbstractListModel>

class QAction;

namespace Union {

class DesktopFileParser;

class DashBackend : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)
    Q_PROPERTY(bool visible READ isVisible WRITE setVisible NOTIFY visibleChanged)

public:
    enum Roles {
        ResultNameRole = Qt::UserRole + 1,
        ResultIconRole,
        ResultTypeRole,
        ResultPathRole,
    };

    explicit DashBackend(QObject *parent = nullptr);
    ~DashBackend() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    QString searchQuery() const;
    void setSearchQuery(const QString &query);

    bool isVisible() const;
    void setVisible(bool visible);

    // Launch the result at the given index
    Q_INVOKABLE void activateResult(int index);

    // D-Bus callable: toggle dash visibility
    Q_INVOKABLE void toggle();

Q_SIGNALS:
    void searchQueryChanged();
    void visibleChanged();

private:
    void performSearch();
    void registerShortcuts();
    void launchCommand(const QString &exec);

    struct SearchResult {
        QString name;
        QString icon;
        QString type;  // "app" or "file"
        QString path;  // Desktop file path or file path
        QString exec;  // Exec command for apps
    };

    QString m_searchQuery;
    QList<SearchResult> m_results;
    bool m_visible = false;
    DesktopFileParser *m_parser = nullptr;
};

} // namespace Union

#endif // UNION_DASH_BACKEND_H
