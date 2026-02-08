// =============================================================================
// Indicators.h - System indicator area in the panel
// =============================================================================
//
// Displays status icons and controls on the right side of the panel:
//   - Volume indicator (speaker icon, future: click to adjust)
//   - Network status (via NetworkManagerQt when available)
//   - Power/session button (lock, logout, shutdown)
//
// Integration notes:
//   - NetworkManagerQt: provides live network status on systems with NM
//   - PulseAudio/PipeWire: volume control planned for Phase 1
//   - Session actions: uses logind/ConsoleKit D-Bus for lock/logout
// =============================================================================

#ifndef UNION_INDICATORS_H
#define UNION_INDICATORS_H

#include <QWidget>

class QLabel;
class QPushButton;

namespace Union {

class Indicators : public QWidget {
    Q_OBJECT

public:
    explicit Indicators(QWidget *parent = nullptr);
    ~Indicators() override;

private Q_SLOTS:
    void onNetworkStateChanged();
    void onSessionButtonClicked();

private:
    void setupIndicators();

    QLabel *m_volumeLabel = nullptr;
    QLabel *m_networkLabel = nullptr;
    QPushButton *m_sessionButton = nullptr;
};

} // namespace Union

#endif // UNION_INDICATORS_H
