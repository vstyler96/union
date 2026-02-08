// =============================================================================
// UnionPanel.h - Main panel widget
// =============================================================================
//
// The top panel spanning the full width of the primary screen. Uses
// KWindowSystem to set window manager hints (dock type, strut reservation)
// so other windows don't overlap it.
//
// Layout:  [AppMenu]  ----  [spacer]  ----  [Indicators] [Clock]
//
// Panel height is 28px, matching Unity 10.10's proportions.
// =============================================================================

#ifndef UNION_PANEL_H
#define UNION_PANEL_H

#include <QWidget>

class QHBoxLayout;

namespace Union {

class AppMenu;
class Indicators;
class Clock;
class ThemeManager;

class UnionPanel : public QWidget {
    Q_OBJECT

public:
    explicit UnionPanel(QWidget *parent = nullptr);
    ~UnionPanel() override;

    // Configure this widget as a dock panel: set window type hints,
    // position at top of screen, and reserve screen strut space.
    void setupAsPanel();

    static constexpr int PanelHeight = 28;

public Q_SLOTS:
    // D-Bus callable: force a refresh of the panel's active window display
    Q_INVOKABLE void refreshActiveWindow();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void setupLayout();
    void applyTheme();

    QHBoxLayout *m_layout = nullptr;
    AppMenu *m_appMenu = nullptr;
    Indicators *m_indicators = nullptr;
    Clock *m_clock = nullptr;
    ThemeManager *m_theme = nullptr;
};

} // namespace Union

#endif // UNION_PANEL_H
