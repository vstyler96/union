// =============================================================================
// DBusUtils.cpp - D-Bus utility functions for inter-component communication
// =============================================================================

#include "DBusUtils.h"

#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QDebug>

namespace Union {

DBusUtils::DBusUtils(QObject *parent)
    : QObject(parent)
{
}

DBusUtils::~DBusUtils() = default;

bool DBusUtils::registerService(const QString &serviceName)
{
    QDBusConnection bus = sessionBus();
    if (!bus.isConnected()) {
        qWarning() << "Union: Cannot connect to session D-Bus."
                    << "Inter-component communication will not work.";
        return false;
    }

    if (!bus.registerService(serviceName)) {
        qWarning() << "Union: Failed to register D-Bus service:" << serviceName
                    << "- is another instance already running?";
        return false;
    }

    qDebug() << "Union: Registered D-Bus service:" << serviceName;
    return true;
}

bool DBusUtils::registerObject(const QString &path, QObject *object)
{
    QDBusConnection bus = sessionBus();
    if (!bus.isConnected()) {
        return false;
    }

    // ExportAllSlots: makes Q_INVOKABLE methods callable over D-Bus
    // ExportAllSignals: makes signals subscribable over D-Bus
    bool ok = bus.registerObject(
        path, object,
        QDBusConnection::ExportAllSlots | QDBusConnection::ExportAllSignals);

    if (!ok) {
        qWarning() << "Union: Failed to register D-Bus object at" << path;
    } else {
        qDebug() << "Union: Registered D-Bus object at" << path;
    }
    return ok;
}

bool DBusUtils::isServiceRunning(const QString &serviceName)
{
    QDBusConnection bus = sessionBus();
    if (!bus.isConnected()) return false;

    QDBusReply<bool> reply = bus.interface()->isServiceRegistered(serviceName);
    return reply.isValid() && reply.value();
}

QDBusConnection DBusUtils::sessionBus()
{
    return QDBusConnection::sessionBus();
}

void DBusUtils::sendToggleDash()
{
    QDBusConnection bus = sessionBus();
    if (!bus.isConnected()) return;

    QDBusMessage msg = QDBusMessage::createMethodCall(
        DBusNames::DashService,
        DBusNames::DashPath,
        DBusNames::DashInterface,
        QStringLiteral("toggle"));

    // Use asyncCall so we don't block the calling component
    bus.asyncCall(msg);
}

void DBusUtils::sendActivateLauncherItem(int index)
{
    QDBusConnection bus = sessionBus();
    if (!bus.isConnected()) return;

    QDBusMessage msg = QDBusMessage::createMethodCall(
        DBusNames::LauncherService,
        DBusNames::LauncherPath,
        DBusNames::LauncherInterface,
        QStringLiteral("activateItem"));
    msg << index;
    bus.asyncCall(msg);
}

void DBusUtils::sendAppLaunched(const QString &desktopId)
{
    QDBusConnection bus = sessionBus();
    if (!bus.isConnected()) return;

    // Send as a signal so any interested component can listen
    QDBusMessage signal = QDBusMessage::createSignal(
        DBusNames::LauncherPath,
        DBusNames::LauncherInterface,
        QStringLiteral("AppLaunched"));
    signal << desktopId;
    bus.send(signal);
}

} // namespace Union
