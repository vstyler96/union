// =============================================================================
// AppIcon.qml - Individual app icon in the launcher sidebar
// =============================================================================
//
// Displays a single app icon with:
//   - Icon from the system theme (via iconName role from C++ model)
//   - Hover highlight effect
//   - Running indicator dot on the left edge
//   - Left-click to launch, right-click for quicklist
//   - Tooltip showing the app name

import QtQuick

Item {
    id: iconRoot

    // Index into the LauncherModel, passed from the delegate
    required property int appIndex

    // Properties from the model roles
    required property string name
    required property string iconName
    required property bool isRunning
    required property bool isPinned

    Rectangle {
        id: iconBackground
        anchors.fill: parent
        anchors.margins: 4
        radius: 6

        // Hover highlight: semi-transparent white overlay
        color: mouseArea.containsMouse ? Qt.rgba(1, 1, 1, 0.15) : "transparent"

        Behavior on color {
            ColorAnimation { duration: 100 }
        }

        // App icon from the system icon theme.
        // Image.source uses "image://theme/iconName" to leverage Qt's
        // icon theme engine (QIconImageProvider).
        Image {
            id: iconImage
            anchors.centerIn: parent
            width: 40
            height: 40
            source: iconRoot.iconName
                    ? "image://theme/" + iconRoot.iconName
                    : ""
            sourceSize: Qt.size(40, 40)
            smooth: true
            visible: status === Image.Ready
        }

        // Fallback: show the first letter of the app name when no icon loads
        Text {
            anchors.centerIn: parent
            text: iconRoot.name ? iconRoot.name.charAt(0).toUpperCase() : "?"
            font.pixelSize: 24
            font.bold: true
            color: "#ffffff"
            visible: !iconImage.visible
        }

        // Running indicator: a white bar on the left edge.
        // In Unity 10.10, running apps show a small triangle/dot indicator.
        Rectangle {
            visible: iconRoot.isRunning
            width: 3
            height: 16
            radius: 1.5
            color: "#ffffff"
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.leftMargin: -2
        }
    }

    // Tooltip showing the app name on hover
    Rectangle {
        id: tooltip
        visible: mouseArea.containsMouse
        x: iconRoot.width + 4
        anchors.verticalCenter: iconRoot.verticalCenter
        width: tooltipText.implicitWidth + 16
        height: tooltipText.implicitHeight + 8
        radius: 4
        color: Qt.rgba(0.15, 0.15, 0.15, 0.95)
        border.color: Qt.rgba(1, 1, 1, 0.1)
        border.width: 1
        z: 100

        Text {
            id: tooltipText
            anchors.centerIn: parent
            text: iconRoot.name
            color: "#ffffff"
            font.pixelSize: 12
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.LeftButton | Qt.RightButton

        onClicked: function(mouse) {
            if (mouse.button === Qt.LeftButton) {
                LauncherModel.launchApp(iconRoot.appIndex)
            } else if (mouse.button === Qt.RightButton) {
                quicklist.visible = !quicklist.visible
            }
        }
    }

    // Right-click quicklist menu
    Quicklist {
        id: quicklist
        visible: false
        x: iconRoot.width + 4
        anchors.verticalCenter: iconRoot.verticalCenter
        appIndex: iconRoot.appIndex
        appName: iconRoot.name
        isPinned: iconRoot.isPinned
    }
}
