// =============================================================================
// Quicklist.qml - Right-click context menu for launcher icons
// =============================================================================
//
// Shows desktop actions from the .desktop file plus common actions:
//   - Desktop actions (e.g., "New Window", "New Private Window")
//   - Separator
//   - Pin to Launcher / Unpin from Launcher
//
// Appears to the right of the app icon when right-clicked.

import QtQuick

Rectangle {
    id: quicklistRoot

    // Properties set by the parent AppIcon delegate
    property int appIndex: -1
    property string appName: ""
    property bool isPinned: true

    width: 220
    height: contentColumn.height + 16
    radius: 6
    color: Qt.rgba(0.15, 0.15, 0.15, 0.95)
    border.color: Qt.rgba(1, 1, 1, 0.15)
    border.width: 1
    z: 200

    // Shadow effect
    Rectangle {
        anchors.fill: parent
        anchors.margins: -1
        radius: 7
        color: "transparent"
        border.color: Qt.rgba(0, 0, 0, 0.3)
        border.width: 1
        z: -1
    }

    Column {
        id: contentColumn
        anchors.top: parent.top
        anchors.topMargin: 8
        anchors.left: parent.left
        anchors.right: parent.right

        // App name header
        Text {
            text: quicklistRoot.appName
            color: "#aaaaaa"
            font.pixelSize: 11
            font.bold: true
            leftPadding: 12
            bottomPadding: 4
        }

        // Separator line
        Rectangle {
            width: parent.width - 16
            height: 1
            anchors.horizontalCenter: parent.horizontalCenter
            color: Qt.rgba(1, 1, 1, 0.1)
        }

        // Pin/Unpin action
        Rectangle {
            width: parent.width
            height: 28
            color: pinArea.containsMouse ? Qt.rgba(0.91, 0.33, 0.13, 0.8) : "transparent"

            Text {
                anchors.verticalCenter: parent.verticalCenter
                leftPadding: 12
                text: quicklistRoot.isPinned ? "Unpin from Launcher" : "Pin to Launcher"
                color: "#ffffff"
                font.pixelSize: 12
            }

            MouseArea {
                id: pinArea
                anchors.fill: parent
                hoverEnabled: true
                onClicked: {
                    LauncherModel.togglePin(quicklistRoot.appIndex)
                    quicklistRoot.visible = false
                }
            }
        }

        // Separator
        Rectangle {
            width: parent.width - 16
            height: 1
            anchors.horizontalCenter: parent.horizontalCenter
            color: Qt.rgba(1, 1, 1, 0.1)
        }

        // Quit action (placeholder - requires running app detection)
        Rectangle {
            width: parent.width
            height: 28
            color: quitArea.containsMouse ? Qt.rgba(0.91, 0.33, 0.13, 0.8) : "transparent"

            Text {
                anchors.verticalCenter: parent.verticalCenter
                leftPadding: 12
                text: "Quit"
                color: "#888888"
                font.pixelSize: 12
            }

            MouseArea {
                id: quitArea
                anchors.fill: parent
                hoverEnabled: true
                onClicked: quicklistRoot.visible = false
            }
        }
    }

    // Close quicklist when clicking outside
    // (parent MouseArea in AppIcon handles this via toggle)
}
