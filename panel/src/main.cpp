// =============================================================================
// Union Panel - Entry Point
// =============================================================================
//
// Launches the top panel as a standalone QWidgets application. The panel
// registers itself on the session D-Bus as org.union.Panel so other
// components (launcher, dash) can communicate with it.
//
// Usage: union-panel [Qt options]
// =============================================================================

#include "UnionPanel.h"
#include "config.h"

#include <DBusUtils.h>

#include <QApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Union Panel"));
    app.setApplicationVersion(QStringLiteral(UNION_VERSION));
    app.setOrganizationName(QStringLiteral("Union Desktop"));
    app.setDesktopFileName(QStringLiteral("union-panel"));

    qDebug() << "Union Panel" << UNION_VERSION << "starting...";

    // Register on D-Bus so other components know we're running
    Union::DBusUtils::registerService(
        QStringLiteral("org.union.Panel"));

    Union::UnionPanel panel;
    panel.show();

    // Register the panel object on D-Bus so other components can
    // call methods on it (e.g., launcher requesting panel update)
    Union::DBusUtils::registerObject(
        QStringLiteral("/org/union/Panel"), &panel);

    return app.exec();
}
