#include "Clock.h"

#include <QHBoxLayout>
#include <QDateTime>

namespace Union {

Clock::Clock(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_label = new QLabel(this);
    m_label->setStyleSheet(QStringLiteral(
        "color: #ffffff; font-size: 13px;"));
    layout->addWidget(m_label);

    // Update the clock every second
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &Clock::updateTime);
    m_timer->start(1000);

    // Show time immediately
    updateTime();
}

Clock::~Clock() = default;

void Clock::updateTime()
{
    // Unity 10.10 style: "Mon 6 Feb  14:30"
    const QDateTime now = QDateTime::currentDateTime();
    m_label->setText(now.toString(QStringLiteral("ddd d MMM  HH:mm")));
}

} // namespace Union
