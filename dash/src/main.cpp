// =============================================================================
// Union Dash - Entry Point
// =============================================================================
//
// Launches the fullscreen search overlay. Triggered by the Super key
// via KGlobalAccel, or can be launched directly for testing.
//
// Registers on D-Bus as org.union.Dash with a toggle() method that
// other components (panel, launcher) can call to show/hide the dash.
//
// Usage: union-dash [Qt options]
// =============================================================================

#include "DashBackend.h"
#include "Lenses.h"
#include "config.h"

#include <DBusUtils.h>

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Union Dash"));
    app.setApplicationVersion(QStringLiteral(UNION_VERSION));
    app.setOrganizationName(QStringLiteral("Union Desktop"));
    app.setDesktopFileName(QStringLiteral("union-dash"));

    qDebug() << "Union Dash" << UNION_VERSION << "starting...";

    // Register on D-Bus
    Union::DBusUtils::registerService(
        QStringLiteral("org.union.Dash"));

    Union::DashBackend backend;
    Union::Lenses lenses;

    // Register the backend on D-Bus so toggle() can be called
    // from other components (e.g., Super key handler in launcher)
    Union::DBusUtils::registerObject(
        QStringLiteral("/org/union/Dash"), &backend);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(
        QStringLiteral("DashModel"), &backend);
    engine.rootContext()->setContextProperty(
        QStringLiteral("Lenses"), &lenses);

    engine.load(QStringLiteral("qrc:/qml/Dash.qml"));

    if (engine.rootObjects().isEmpty()) {
        qCritical() << "Union Dash: Failed to load QML";
        return 1;
    }

    return app.exec();
}
