// =============================================================================
// Lenses.cpp - Search category management for the Dash
// =============================================================================

#include "Lenses.h"
#include "config.h"

namespace Union {

Lenses::Lenses(QObject *parent)
    : QObject(parent)
{
}

Lenses::~Lenses() = default;

QString Lenses::activeLens() const
{
    return m_activeLens;
}

void Lenses::setActiveLens(const QString &lens)
{
    if (m_activeLens != lens) {
        m_activeLens = lens;
        Q_EMIT activeLensChanged();
    }
}

QStringList Lenses::availableLenses() const
{
    QStringList lenses;
    lenses << QStringLiteral("applications");

#if HAVE_BALOO
    lenses << QStringLiteral("files");
#endif

    return lenses;
}

QString Lenses::lensDisplayName(const QString &lens) const
{
    if (lens == QStringLiteral("applications")) return QStringLiteral("Apps");
    if (lens == QStringLiteral("files"))        return QStringLiteral("Files");
    return lens;
}

} // namespace Union
