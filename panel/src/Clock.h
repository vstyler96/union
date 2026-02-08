#ifndef UNION_CLOCK_H
#define UNION_CLOCK_H

#include <QWidget>
#include <QLabel>
#include <QTimer>

namespace Union {

/**
 * Clock widget displayed at the far right of the panel.
 *
 * Shows the current time and date, updating every second.
 * Clicking opens a calendar dropdown popup (planned for Phase 1).
 *
 * Format follows Unity 10.10 convention:
 *   "Mon 6 Feb  14:30"
 */
class Clock : public QWidget {
    Q_OBJECT

public:
    explicit Clock(QWidget *parent = nullptr);
    ~Clock() override;

private Q_SLOTS:
    void updateTime();

private:
    QLabel *m_label = nullptr;
    QTimer *m_timer = nullptr;
};

} // namespace Union

#endif // UNION_CLOCK_H
