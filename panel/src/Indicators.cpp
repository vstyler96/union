// =============================================================================
// Indicators.cpp - System indicator area in the panel
// =============================================================================

#include "Indicators.h"
#include "config.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPushButton>
#include <QProcess>
#include <QDebug>

// Conditional NetworkManagerQt support.
// Build with -Denable_network_indicator=true to enable live network status.
#if HAVE_NETWORKMANAGER
#include <NetworkManagerQt/Manager>
#endif

namespace Union {

Indicators::Indicators(QWidget *parent)
    : QWidget(parent)
{
    setupIndicators();
}

Indicators::~Indicators() = default;

void Indicators::setupIndicators()
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    // --- Volume indicator ---
    // Shows a music note character as placeholder. Phase 1 will replace
    // this with a proper speaker icon and PulseAudio/PipeWire integration.
    m_volumeLabel = new QLabel(QStringLiteral("\u266A"), this);
    m_volumeLabel->setStyleSheet(QStringLiteral(
        "color: #cccccc; font-size: 14px;"));
    m_volumeLabel->setToolTip(QStringLiteral("Volume"));
    layout->addWidget(m_volumeLabel);

    // --- Network indicator ---
    m_networkLabel = new QLabel(this);
    m_networkLabel->setStyleSheet(QStringLiteral(
        "color: #cccccc; font-size: 14px;"));
    layout->addWidget(m_networkLabel);

#if HAVE_NETWORKMANAGER
    // Connect to NetworkManagerQt for live connectivity updates.
    // The notifier singleton emits statusChanged whenever NM reports
    // a connectivity state transition.
    connect(NetworkManager::notifier(),
            &NetworkManager::Notifier::statusChanged,
            this, &Indicators::onNetworkStateChanged);
    onNetworkStateChanged();
#else
    m_networkLabel->setText(QStringLiteral("\u25CF"));
    m_networkLabel->setToolTip(QStringLiteral("Network"));
#endif

    // --- Session/power button ---
    // Provides lock, logout, and shutdown actions via a dropdown menu.
    // In Unity 10.10 this was the "power cog" icon at the far right.
    m_sessionButton = new QPushButton(QStringLiteral("\u23FB"), this);
    m_sessionButton->setFlat(true);
    m_sessionButton->setStyleSheet(QStringLiteral(
        "QPushButton { color: #cccccc; font-size: 14px; border: none; padding: 2px 6px; }"
        "QPushButton:hover { background-color: rgba(255,255,255,40); border-radius: 3px; }"));
    m_sessionButton->setToolTip(QStringLiteral("Session"));

    // Build session menu
    auto *sessionMenu = new QMenu(this);
    sessionMenu->setStyleSheet(QStringLiteral(
        "QMenu { background-color: #2c2c2c; color: #ffffff; border: 1px solid #555; }"
        "QMenu::item:selected { background-color: #E95420; }"));

    sessionMenu->addAction(QStringLiteral("Lock Screen"), this, []() {
        // loginctl lock-session is the standard way on systemd-based systems
        QProcess::startDetached(QStringLiteral("loginctl"),
                                {QStringLiteral("lock-session")});
    });
    sessionMenu->addAction(QStringLiteral("Log Out"), this, []() {
        // Send logout request to the session manager
        QProcess::startDetached(QStringLiteral("loginctl"),
                                {QStringLiteral("terminate-session"),
                                 QStringLiteral("self")});
    });
    sessionMenu->addSeparator();
    sessionMenu->addAction(QStringLiteral("Shut Down..."), this, []() {
        QProcess::startDetached(QStringLiteral("systemctl"),
                                {QStringLiteral("poweroff")});
    });
    sessionMenu->addAction(QStringLiteral("Restart..."), this, []() {
        QProcess::startDetached(QStringLiteral("systemctl"),
                                {QStringLiteral("reboot")});
    });

    m_sessionButton->setMenu(sessionMenu);
    layout->addWidget(m_sessionButton);
}

void Indicators::onNetworkStateChanged()
{
#if HAVE_NETWORKMANAGER
    const auto status = NetworkManager::status();

    switch (status) {
    case NetworkManager::Connected:
        m_networkLabel->setText(QStringLiteral("\u25CF"));  // filled circle
        m_networkLabel->setToolTip(QStringLiteral("Connected"));
        break;
    case NetworkManager::Connecting:
        m_networkLabel->setText(QStringLiteral("\u25CB"));  // empty circle
        m_networkLabel->setToolTip(QStringLiteral("Connecting..."));
        break;
    case NetworkManager::Disconnected:
        m_networkLabel->setText(QStringLiteral("\u25CB"));
        m_networkLabel->setToolTip(QStringLiteral("Disconnected"));
        break;
    default:
        m_networkLabel->setText(QStringLiteral("\u25CB"));
        m_networkLabel->setToolTip(QStringLiteral("Network: Unknown"));
        break;
    }
#endif
}

void Indicators::onSessionButtonClicked()
{
    // The menu is attached to the button, so clicking shows it automatically
}

} // namespace Union
