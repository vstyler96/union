// =============================================================================
// Dash.qml - Fullscreen search overlay
// =============================================================================
//
// A translucent fullscreen overlay triggered by the Super key.
// Features:
//   - Blurred dark background (70% opacity)
//   - Large centered search box with placeholder text
//   - Type-to-search: typing immediately filters results
//   - Results grid showing matched applications
//   - Escape or background click to dismiss
//   - Fade in/out animation (150ms)

import QtQuick
import QtQuick.Window
import QtQuick.Controls

Window {
    id: root
    visible: DashModel.visible
    visibility: Window.FullScreen
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
    color: "transparent"

    // Fade in/out animation
    opacity: DashModel.visible ? 1.0 : 0.0
    Behavior on opacity {
        NumberAnimation { duration: 150; easing.type: Easing.OutQuad }
    }

    // Dark translucent background
    Rectangle {
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, 0.7)

        // Click background to dismiss
        MouseArea {
            anchors.fill: parent
            onClicked: DashModel.visible = false
        }

        // Search box container
        Rectangle {
            id: searchBox
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: parent.height * 0.12
            width: 620
            height: 52
            radius: 8
            color: Qt.rgba(1, 1, 1, 0.12)
            border.color: Qt.rgba(1, 1, 1, 0.2)
            border.width: 1

            // Search icon
            Text {
                id: searchIcon
                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.verticalCenter: parent.verticalCenter
                text: "\u{1F50D}" // magnifying glass
                font.pixelSize: 18
                color: "#888888"
            }

            TextInput {
                id: searchInput
                anchors.left: searchIcon.right
                anchors.leftMargin: 12
                anchors.right: clearButton.left
                anchors.rightMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                color: "#ffffff"
                font.pixelSize: 22
                focus: DashModel.visible
                clip: true

                onTextChanged: DashModel.searchQuery = text

                // Reset input when dash is hidden
                Connections {
                    target: DashModel
                    function onVisibleChanged() {
                        if (DashModel.visible) {
                            searchInput.forceActiveFocus()
                        } else {
                            searchInput.text = ""
                        }
                    }
                }
            }

            // Placeholder text
            Text {
                anchors.left: searchIcon.right
                anchors.leftMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                text: "Search applications..."
                color: "#666666"
                font.pixelSize: 22
                visible: searchInput.text.length === 0
            }

            // Clear button
            Text {
                id: clearButton
                anchors.right: parent.right
                anchors.rightMargin: 16
                anchors.verticalCenter: parent.verticalCenter
                text: "\u2715" // X mark
                font.pixelSize: 16
                color: "#888888"
                visible: searchInput.text.length > 0

                MouseArea {
                    anchors.fill: parent
                    anchors.margins: -8
                    onClicked: searchInput.text = ""
                }
            }
        }

        // Results count indicator
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: searchBox.bottom
            anchors.topMargin: 8
            text: DashModel.rowCount() > 0
                  ? DashModel.rowCount() + " results"
                  : (searchInput.text.length > 0 ? "No results found" : "")
            color: "#888888"
            font.pixelSize: 12
            visible: searchInput.text.length > 0
        }

        // Search results grid
        SearchResults {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: searchBox.bottom
            anchors.topMargin: 32
            width: 720
            height: parent.height * 0.55
        }
    }

    // Keyboard handling
    Keys.onEscapePressed: DashModel.visible = false
    Keys.onReturnPressed: {
        // Launch first result on Enter
        if (DashModel.rowCount() > 0) {
            DashModel.activateResult(0)
        }
    }
}
