// =============================================================================
// DesktopFileParser.h - Parse freedesktop.org .desktop files
// =============================================================================
//
// Parses .desktop entry files following the freedesktop.org Desktop Entry
// Specification. Scans /usr/share/applications/ and other XDG data directories.
//
// The parser handles:
//   - Standard keys (Name, Exec, Icon, Type, Categories, etc.)
//   - Localized values (Name[es]=Firefox)
//   - Desktop Actions (quicklist items like "New Window")
//   - Field code stripping in Exec lines (%f, %u, %U, etc.)
//   - NoDisplay and Hidden filtering
//   - Subdirectory scanning with proper ID generation
//
// Used by the Launcher (pinned/running apps) and Dash (app search).
// =============================================================================

#ifndef UNION_DESKTOP_FILE_PARSER_H
#define UNION_DESKTOP_FILE_PARSER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QIcon>
#include <QList>
#include <QMap>
#include <QVector>

namespace Union {

// Represents a single quicklist action from a .desktop file's Actions= field.
// Example: Firefox has "New Window" and "New Private Window" actions.
struct DesktopAction {
    QString id;       // Action identifier (e.g., "new-window")
    QString name;     // Human-readable name (e.g., "New Window")
    QString exec;     // Command to execute for this action
    QString iconName; // Optional icon for the action
};

// Fully parsed .desktop file with all relevant fields.
struct DesktopEntry {
    QString filePath;       // Absolute path to the .desktop file
    QString id;             // Desktop file ID (e.g., "firefox.desktop")
    QString name;           // Localized application name
    QString genericName;    // Generic name (e.g., "Web Browser")
    QString comment;        // Short description / tooltip
    QString exec;           // Command to execute (field codes stripped)
    QString rawExec;        // Original Exec line before processing
    QString icon;           // Icon name for QIcon::fromTheme()
    QString tryExec;        // Binary to check for existence
    QString wmClass;        // StartupWMClass for matching running windows
    QStringList categories; // Freedesktop categories (Network, WebBrowser, etc.)
    QStringList mimeTypes;  // Supported MIME types
    QStringList keywords;   // Extra search keywords
    QVector<DesktopAction> desktopActions; // Quicklist actions

    bool noDisplay = false; // If true, don't show in menus
    bool hidden = false;    // If true, user has deleted this entry
    bool terminal = false;  // If true, run in a terminal emulator

    // Returns true if this entry should be shown in app listings
    bool isVisible() const { return !noDisplay && !hidden; }

    // Returns true if this entry represents a launchable application
    bool isApplication() const { return !exec.isEmpty(); }
};

// Scans XDG application directories and parses .desktop files.
// Provides a cached, searchable collection of all installed applications.
class DesktopFileParser : public QObject {
    Q_OBJECT

public:
    explicit DesktopFileParser(QObject *parent = nullptr);
    ~DesktopFileParser() override;

    // Scan all XDG application directories and parse every .desktop file.
    // Call this at startup, then use the accessor methods below.
    void refresh();

    // Get all visible application entries (filters out NoDisplay/Hidden)
    QList<DesktopEntry> allApplications() const;

    // Get all entries including hidden/NoDisplay ones
    QList<DesktopEntry> allEntries() const;

    // Look up a specific entry by its desktop file ID (e.g., "firefox.desktop")
    DesktopEntry entryById(const QString &id) const;

    // Look up an entry by its StartupWMClass (for matching running windows to icons)
    DesktopEntry entryByWmClass(const QString &wmClass) const;

    // Search entries by name, generic name, keywords, or comment.
    // Returns entries sorted by match quality (exact prefix > substring > keyword).
    QList<DesktopEntry> search(const QString &query) const;

    // Parse a single .desktop file. Static so it can be used standalone.
    static DesktopEntry parseFile(const QString &filePath);

    // Strip field codes (%f, %u, %U, %F, etc.) from an Exec line.
    static QString stripFieldCodes(const QString &exec);

Q_SIGNALS:
    // Emitted when refresh() completes and the application list may have changed
    void applicationsChanged();

private:
    // Get the list of directories to scan for .desktop files per XDG spec.
    static QStringList applicationDirectories();

    // All parsed entries, keyed by desktop file ID for fast lookup
    QMap<QString, DesktopEntry> m_entries;
};

} // namespace Union

#endif // UNION_DESKTOP_FILE_PARSER_H
