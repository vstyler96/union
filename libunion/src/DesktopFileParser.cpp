// =============================================================================
// DesktopFileParser.cpp - Parse freedesktop.org .desktop files
// =============================================================================
//
// Implements manual parsing of .desktop files rather than using QSettings,
// because the Desktop Entry format has group-based sections ([Desktop Entry],
// [Desktop Action X]) and localized keys (Name[fr]=...) that QSettings
// doesn't handle correctly.

#include "DesktopFileParser.h"

#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QLocale>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTextStream>
#include <QDebug>

#include <algorithm>

namespace Union {

DesktopFileParser::DesktopFileParser(QObject *parent)
    : QObject(parent)
{
    refresh();
}

DesktopFileParser::~DesktopFileParser() = default;

void DesktopFileParser::refresh()
{
    m_entries.clear();

    const QStringList dirs = applicationDirectories();

    for (const QString &dirPath : dirs) {
        // Recurse into subdirectories (e.g., /usr/share/applications/kde/)
        QDirIterator it(dirPath, {QStringLiteral("*.desktop")},
                        QDir::Files, QDirIterator::Subdirectories);

        while (it.hasNext()) {
            const QString filePath = it.next();

            // Build the desktop file ID per the spec: the relative path from
            // the applications dir with '/' replaced by '-'.
            // e.g., /usr/share/applications/kde/dolphin.desktop -> kde-dolphin.desktop
            QString id = QDir(dirPath).relativeFilePath(filePath);
            id.replace(QLatin1Char('/'), QLatin1Char('-'));

            // Earlier directories in XDG_DATA_DIRS have higher priority.
            // Skip duplicates from lower-priority directories.
            if (m_entries.contains(id)) {
                continue;
            }

            DesktopEntry entry = parseFile(filePath);
            if (!entry.name.isEmpty()) {
                entry.id = id;
                m_entries.insert(id, entry);
            }
        }
    }

    qDebug() << "DesktopFileParser: found" << m_entries.size() << "applications";
    Q_EMIT applicationsChanged();
}

QList<DesktopEntry> DesktopFileParser::allApplications() const
{
    QList<DesktopEntry> result;
    for (const auto &entry : m_entries) {
        if (entry.isVisible() && entry.isApplication()) {
            result.append(entry);
        }
    }
    // Sort alphabetically by name for consistent display
    std::sort(result.begin(), result.end(),
              [](const DesktopEntry &a, const DesktopEntry &b) {
                  return a.name.compare(b.name, Qt::CaseInsensitive) < 0;
              });
    return result;
}

QList<DesktopEntry> DesktopFileParser::allEntries() const
{
    QList<DesktopEntry> result;
    result.reserve(m_entries.size());
    for (const auto &entry : m_entries) {
        result.append(entry);
    }
    return result;
}

DesktopEntry DesktopFileParser::entryById(const QString &id) const
{
    return m_entries.value(id);
}

DesktopEntry DesktopFileParser::entryByWmClass(const QString &wmClass) const
{
    if (wmClass.isEmpty()) {
        return {};
    }

    // First: exact match on StartupWMClass (case-insensitive per convention)
    for (const auto &entry : m_entries) {
        if (entry.wmClass.compare(wmClass, Qt::CaseInsensitive) == 0) {
            return entry;
        }
    }

    // Second: match the WM class against the desktop file ID stem.
    // Many apps set WM_CLASS to their binary name, which often matches
    // the .desktop filename (e.g., "firefox" matches "firefox.desktop").
    const QString wmLower = wmClass.toLower();
    for (const auto &entry : m_entries) {
        const QString idStem = entry.id.chopped(8).toLower(); // remove ".desktop"
        if (idStem == wmLower || idStem.endsWith(QLatin1Char('-') + wmLower)) {
            return entry;
        }
    }

    // Third: try matching against the binary name from the Exec line
    for (const auto &entry : m_entries) {
        if (entry.exec.isEmpty()) continue;
        const QString binary = entry.exec.section(QLatin1Char(' '), 0, 0);
        const QString binaryName = binary.section(QLatin1Char('/'), -1);
        if (binaryName.compare(wmClass, Qt::CaseInsensitive) == 0) {
            return entry;
        }
    }

    return {};
}

QList<DesktopEntry> DesktopFileParser::search(const QString &query) const
{
    if (query.isEmpty()) {
        return allApplications();
    }

    const QString q = query.toLower();

    // Score each visible application entry against the query.
    // Higher score = better match. We use a simple ranking:
    //   3 = name starts with query (best)
    //   2 = name contains query
    //   1 = generic name, keywords, or comment contains query
    //   0 = no match
    struct ScoredEntry {
        DesktopEntry entry;
        int score;
    };

    QList<ScoredEntry> scored;
    for (const auto &entry : m_entries) {
        if (!entry.isVisible() || !entry.isApplication()) {
            continue;
        }

        int score = 0;
        const QString nameLower = entry.name.toLower();

        if (nameLower.startsWith(q)) {
            score = 3;
        } else if (nameLower.contains(q)) {
            score = 2;
        } else if (entry.genericName.toLower().contains(q)) {
            score = 1;
        } else if (entry.comment.toLower().contains(q)) {
            score = 1;
        } else {
            // Check keywords
            for (const QString &kw : entry.keywords) {
                if (kw.toLower().contains(q)) {
                    score = 1;
                    break;
                }
            }
            // Check categories as last resort
            if (score == 0) {
                for (const QString &cat : entry.categories) {
                    if (cat.toLower().contains(q)) {
                        score = 1;
                        break;
                    }
                }
            }
        }

        if (score > 0) {
            scored.append({entry, score});
        }
    }

    // Sort by score descending, then alphabetically
    std::sort(scored.begin(), scored.end(),
              [](const ScoredEntry &a, const ScoredEntry &b) {
                  if (a.score != b.score) return a.score > b.score;
                  return a.entry.name.compare(b.entry.name, Qt::CaseInsensitive) < 0;
              });

    QList<DesktopEntry> result;
    result.reserve(scored.size());
    for (const auto &s : scored) {
        result.append(s.entry);
    }
    return result;
}

DesktopEntry DesktopFileParser::parseFile(const QString &filePath)
{
    DesktopEntry entry;
    entry.filePath = filePath;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return entry;
    }

    QTextStream stream(&file);

    // Determine locale keys for localized value lookups.
    // The spec defines: lang_COUNTRY@MODIFIER, lang_COUNTRY, lang@MODIFIER, lang
    const QLocale locale;
    const QString langCountry = locale.name();                         // e.g., "en_US"
    const QString lang = langCountry.section(QLatin1Char('_'), 0, 0);  // e.g., "en"

    // Parse into groups of key-value pairs
    QString currentGroup;
    QMap<QString, QMap<QString, QString>> groups;

    while (!stream.atEnd()) {
        QString line = stream.readLine().trimmed();

        if (line.isEmpty() || line.startsWith(QLatin1Char('#'))) {
            continue;
        }

        // Group header: [Desktop Entry] or [Desktop Action foo]
        if (line.startsWith(QLatin1Char('[')) && line.endsWith(QLatin1Char(']'))) {
            currentGroup = line.mid(1, line.length() - 2);
            continue;
        }

        // Key=Value pair
        const int eqPos = line.indexOf(QLatin1Char('='));
        if (eqPos <= 0) continue;

        const QString key = line.left(eqPos).trimmed();
        const QString value = line.mid(eqPos + 1).trimmed();
        groups[currentGroup][key] = value;
    }

    // Helper lambda: get a localized value, trying locale variants first
    auto localizedValue = [&](const QMap<QString, QString> &group,
                              const QString &key) -> QString {
        // Try full locale (Name[en_US])
        QString locKey = key + QLatin1Char('[') + langCountry + QLatin1Char(']');
        auto it = group.find(locKey);
        if (it != group.end()) return it.value();

        // Try language only (Name[en])
        locKey = key + QLatin1Char('[') + lang + QLatin1Char(']');
        it = group.find(locKey);
        if (it != group.end()) return it.value();

        // Fall back to unlocalized key
        return group.value(key);
    };

    // Parse [Desktop Entry] main group
    const auto &main = groups[QStringLiteral("Desktop Entry")];

    // Only handle Application type (not Link or Directory)
    const QString type = main.value(QStringLiteral("Type"));
    if (type != QStringLiteral("Application")) {
        return entry;
    }

    entry.name        = localizedValue(main, QStringLiteral("Name"));
    entry.genericName = localizedValue(main, QStringLiteral("GenericName"));
    entry.comment     = localizedValue(main, QStringLiteral("Comment"));
    entry.icon        = main.value(QStringLiteral("Icon"));
    entry.rawExec     = main.value(QStringLiteral("Exec"));
    entry.exec        = stripFieldCodes(entry.rawExec);
    entry.tryExec     = main.value(QStringLiteral("TryExec"));
    entry.wmClass     = main.value(QStringLiteral("StartupWMClass"));
    entry.noDisplay   = main.value(QStringLiteral("NoDisplay")).compare(
                            QStringLiteral("true"), Qt::CaseInsensitive) == 0;
    entry.hidden      = main.value(QStringLiteral("Hidden")).compare(
                            QStringLiteral("true"), Qt::CaseInsensitive) == 0;
    entry.terminal    = main.value(QStringLiteral("Terminal")).compare(
                            QStringLiteral("true"), Qt::CaseInsensitive) == 0;

    // Parse semicolon-separated list fields
    const QString cats = main.value(QStringLiteral("Categories"));
    if (!cats.isEmpty()) {
        entry.categories = cats.split(QLatin1Char(';'), Qt::SkipEmptyParts);
    }

    const QString mimes = main.value(QStringLiteral("MimeType"));
    if (!mimes.isEmpty()) {
        entry.mimeTypes = mimes.split(QLatin1Char(';'), Qt::SkipEmptyParts);
    }

    const QString keywords = localizedValue(main, QStringLiteral("Keywords"));
    if (!keywords.isEmpty()) {
        entry.keywords = keywords.split(QLatin1Char(';'), Qt::SkipEmptyParts);
    }

    // Parse desktop actions (quicklist items).
    // The Actions= key lists action IDs, each having a [Desktop Action X] group.
    const QString actionsStr = main.value(QStringLiteral("Actions"));
    if (!actionsStr.isEmpty()) {
        const QStringList actionIds = actionsStr.split(QLatin1Char(';'), Qt::SkipEmptyParts);
        for (const QString &actionId : actionIds) {
            const QString groupName = QStringLiteral("Desktop Action ") + actionId;
            if (groups.contains(groupName)) {
                const auto &actionGroup = groups[groupName];
                DesktopAction action;
                action.id = actionId;
                action.name = localizedValue(actionGroup, QStringLiteral("Name"));
                action.exec = stripFieldCodes(actionGroup.value(QStringLiteral("Exec")));
                action.iconName = actionGroup.value(QStringLiteral("Icon"));
                if (!action.name.isEmpty()) {
                    entry.desktopActions.append(action);
                }
            }
        }
    }

    return entry;
}

QString DesktopFileParser::stripFieldCodes(const QString &exec)
{
    if (exec.isEmpty()) return exec;

    // Field codes from the Desktop Entry Specification:
    //   %f single file, %F file list, %u single URL, %U URL list
    //   %d %D %n %N deprecated, %i icon, %c caption, %k desktop file path
    // We strip them because we launch apps without file arguments.
    static const QRegularExpression fieldCodeRe(QStringLiteral("\\s*%[fFuUdDnNickvm]"));

    QString result = exec;
    result.remove(fieldCodeRe);
    return result.simplified();
}

QStringList DesktopFileParser::applicationDirectories()
{
    QStringList dirs;

    // QStandardPaths::ApplicationsLocation returns the XDG application dirs
    // in priority order (user dir first, then system dirs)
    const QStringList xdgDirs = QStandardPaths::standardLocations(
        QStandardPaths::ApplicationsLocation);

    for (const QString &dir : xdgDirs) {
        if (QDir(dir).exists()) {
            dirs.append(dir);
        }
    }

    // Ensure /usr/share/applications is always included as fallback
    const QString systemDir = QStringLiteral("/usr/share/applications");
    if (!dirs.contains(systemDir) && QDir(systemDir).exists()) {
        dirs.append(systemDir);
    }

    const QString localDir = QStringLiteral("/usr/local/share/applications");
    if (!dirs.contains(localDir) && QDir(localDir).exists()) {
        dirs.append(localDir);
    }

    return dirs;
}

} // namespace Union
