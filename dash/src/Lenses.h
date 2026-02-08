// =============================================================================
// Lenses.h - Search category management for the Dash
// =============================================================================
//
// A "lens" is a search category inspired by Unity's lens system:
//   - "applications" : searches installed .desktop files (always available)
//   - "files"        : searches files via Baloo (when enabled)
//   - "all"          : searches all categories
//
// The active lens determines which search backends the DashBackend uses.
// QML binds to activeLens and availableLenses to display lens tabs.
// =============================================================================

#ifndef UNION_LENSES_H
#define UNION_LENSES_H

#include <QObject>
#include <QString>
#include <QStringList>

namespace Union {

class Lenses : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString activeLens READ activeLens WRITE setActiveLens NOTIFY activeLensChanged)
    Q_PROPERTY(QStringList availableLenses READ availableLenses CONSTANT)

public:
    explicit Lenses(QObject *parent = nullptr);
    ~Lenses() override;

    QString activeLens() const;
    void setActiveLens(const QString &lens);

    // Returns the list of available lens identifiers
    QStringList availableLenses() const;

    // Get a human-readable display name for a lens identifier
    Q_INVOKABLE QString lensDisplayName(const QString &lens) const;

Q_SIGNALS:
    void activeLensChanged();

private:
    QString m_activeLens = QStringLiteral("applications");
};

} // namespace Union

#endif // UNION_LENSES_H
