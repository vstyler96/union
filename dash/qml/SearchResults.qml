// =============================================================================
// SearchResults.qml - Grid display of search results in the Dash
// =============================================================================
//
// Displays search results in a flowing grid layout. Each cell shows
// the application icon and name. Clicking a result launches it.
// Supports both app results and file results with appropriate icons.

import QtQuick

GridView {
    id: resultsGrid
    model: DashModel
    cellWidth: 130
    cellHeight: 130
    clip: true

    // Smooth appearance animation for new results
    add: Transition {
        NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 150 }
    }

    delegate: Item {
        id: resultDelegate
        width: resultsGrid.cellWidth
        height: resultsGrid.cellHeight

        // Required properties from model roles
        required property int index
        required property string resultName
        required property string resultIcon
        required property string resultType

        Rectangle {
            anchors.fill: parent
            anchors.margins: 4
            radius: 8
            color: resultMouseArea.containsMouse
                   ? Qt.rgba(1, 1, 1, 0.12)
                   : "transparent"

            Behavior on color {
                ColorAnimation { duration: 100 }
            }

            Column {
                anchors.centerIn: parent
                spacing: 8

                // App/file icon from the system theme
                Image {
                    id: resultIcon
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 48
                    height: 48
                    source: resultDelegate.resultIcon
                            ? "image://theme/" + resultDelegate.resultIcon
                            : ""
                    sourceSize: Qt.size(48, 48)
                    smooth: true
                    visible: status === Image.Ready
                }

                // Fallback icon placeholder
                Rectangle {
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 48
                    height: 48
                    radius: 8
                    color: Qt.rgba(1, 1, 1, 0.08)
                    visible: !resultIcon.visible

                    Text {
                        anchors.centerIn: parent
                        text: resultDelegate.resultName
                              ? resultDelegate.resultName.charAt(0).toUpperCase()
                              : "?"
                        font.pixelSize: 22
                        font.bold: true
                        color: "#cccccc"
                    }
                }

                // Result name label
                Text {
                    text: resultDelegate.resultName || ""
                    color: "#ffffff"
                    font.pixelSize: 11
                    width: resultsGrid.cellWidth - 16
                    horizontalAlignment: Text.AlignHCenter
                    elide: Text.ElideRight
                    maximumLineCount: 2
                    wrapMode: Text.WordWrap
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                // Result type badge (only for files)
                Text {
                    visible: resultDelegate.resultType === "file"
                    text: "File"
                    color: "#888888"
                    font.pixelSize: 9
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }

        MouseArea {
            id: resultMouseArea
            anchors.fill: parent
            hoverEnabled: true
            onClicked: DashModel.activateResult(resultDelegate.index)
        }
    }
}
