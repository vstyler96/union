// =============================================================================
// Launcher.qml - Main launcher sidebar
// =============================================================================
//
// A vertical bar on the left edge of the screen displaying pinned and
// running application icons. Implements autohide behavior:
//   - 64px wide when visible
//   - Slides to show only a 4px peek strip when mouse leaves
//   - Smooth 200ms animation on show/hide
//   - Running apps show a white dot indicator on the left edge

import QtQuick
import QtQuick.Window

Window {
    id: root
    visible: true
    width: 64
    height: Screen.height
    x: 0
    y: 0

    // Frameless dock-like window that stays on top.
    // Qt.Tool prevents it from appearing in the taskbar.
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.Tool
    color: "transparent"

    // Track whether the mouse is hovering over the launcher
    property bool hovered: false

    // The visible width depends on hover state:
    // Full width when hovered, 4px peek strip when not
    property int visibleWidth: hovered ? 64 : 4

    // Semi-transparent dark background matching Unity 10.10 launcher
    Rectangle {
        id: background
        width: root.visibleWidth
        height: parent.height
        color: Qt.rgba(0.17, 0.17, 0.17, 0.92)

        // Subtle right border for visual separation
        Rectangle {
            anchors.right: parent.right
            width: 1
            height: parent.height
            color: Qt.rgba(1, 1, 1, 0.1)
        }

        // Smooth slide animation for autohide
        Behavior on width {
            NumberAnimation {
                duration: 200
                easing.type: Easing.OutQuad
            }
        }

        // App icon list from the C++ backend model
        ListView {
            id: appList
            anchors.fill: parent
            anchors.topMargin: 8
            anchors.bottomMargin: 8
            model: LauncherModel
            spacing: 4
            clip: true
            visible: root.hovered

            // Fade in/out when autohide toggles
            opacity: root.hovered ? 1.0 : 0.0
            Behavior on opacity {
                NumberAnimation { duration: 150 }
            }

            delegate: AppIcon {
                width: 64
                height: 64
                appIndex: index
            }
        }
    }

    // Mouse area covering the full launcher region (including peek strip).
    // When the mouse enters the 4px strip, we expand to full width.
    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        propagateComposedEvents: true

        onEntered: root.hovered = true
        onExited: root.hovered = false

        // Pass clicks through to the app icons
        onClicked: function(mouse) { mouse.accepted = false }
        onPressed: function(mouse) { mouse.accepted = false }
    }
}
