// =============================================================================
// Union Launcher - Entry Point
// =============================================================================
//
// Launches the left sidebar as a QML application. The C++ LauncherBackend
// model is exposed to the QML engine via context property so the QML UI
// can access app data, launch apps, and manage pins.
//
// Usage: union-launcher [Qt options]
// =============================================================================

#include "LauncherBackend.h"
#include "config.h"

#include <DBusUtils.h>

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Union Launcher"));
    app.setApplicationVersion(QStringLiteral(UNION_VERSION));
    app.setOrganizationName(QStringLiteral("Union Desktop"));
    app.setDesktopFileName(QStringLiteral("union-launcher"));

    qDebug() << "Union Launcher" << UNION_VERSION << "starting...";

    // Register on D-Bus for inter-component communication
    Union::DBusUtils::registerService(
        QStringLiteral("org.union.Launcher"));

    // Create the backend model and expose it to QML
    Union::LauncherBackend backend;

    // Register the backend on D-Bus so other components can call
    // activateItem() for Super+N shortcuts
    Union::DBusUtils::registerObject(
        QStringLiteral("/org/union/Launcher"), &backend);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(
        QStringLiteral("LauncherModel"), &backend);

    // Load QML from compiled-in resources (resources.qrc)
    engine.load(QStringLiteral("qrc:/qml/Launcher.qml"));

    if (engine.rootObjects().isEmpty()) {
        qCritical() << "Union Launcher: Failed to load QML";
        return 1;
    }

    return app.exec();
}
