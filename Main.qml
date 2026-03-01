import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    visible: true
    width: 900
    height: 620
    title: "Producer-Consumer Logger"
    color: "#1e1e2e"

    // ── Header ──
    header: ToolBar {
        background: Rectangle { color: "#313244" }
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 16
            anchors.rightMargin: 16

            Label {
                text: "Live Log Feed"
                font.pixelSize: 18
                font.bold: true
                color: "#cdd6f4"
            }

            Item { Layout.fillWidth: true }

            Label {
                text: logModel.count + " entries"
                color: "#a6adc8"
                font.pixelSize: 13
            }

            Button {
                text: "Clear"
                onClicked: logModel.clear()
                background: Rectangle {
                    color: parent.hovered ? "#45475a" : "#313244"
                    border.color: "#585b70"
                    radius: 4
                }
                contentItem: Text {
                    text: parent.text
                    color: "#cdd6f4"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }

    // ── Log List ──
    ListView {
        id: logView
        anchors.fill: parent
        anchors.margins: 8
        model: logModel
        clip: true
        spacing: 2

        // Auto-scroll to the bottom when new entries arrive
        onCountChanged: {
            Qt.callLater(function() {
                logView.positionViewAtEnd();
            });
        }

        delegate: Rectangle {
            required property string formatted
            required property string source
            required property string severity
            required property string timestamp
            required property string message

            width: logView.width
            height: logRow.implicitHeight + 8
            radius: 3
            color: {
                if (severity === "ERROR")   return "#302028";
                if (severity === "WARNING") return "#302c20";
                return index % 2 === 0 ? "#1e1e2e" : "#232336";
            }

            RowLayout {
                id: logRow
                anchors.fill: parent
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                spacing: 10

                // Timestamp
                Label {
                    text: timestamp
                    font.family: "Consolas"
                    font.pixelSize: 12
                    color: "#6c7086"
                    Layout.preferredWidth: 90
                }

                // Severity badge
                Rectangle {
                    Layout.preferredWidth: 68
                    Layout.preferredHeight: 20
                    radius: 3
                    color: {
                        if (severity === "ERROR")   return "#f38ba8";
                        if (severity === "WARNING") return "#fab387";
                        if (severity === "INFO")    return "#89b4fa";
                        return "#a6adc8";  // DEBUG
                    }
                    Label {
                        anchors.centerIn: parent
                        text: severity
                        font.pixelSize: 10
                        font.bold: true
                        color: "#1e1e2e"
                    }
                }

                // Source badge
                Rectangle {
                    Layout.preferredWidth: 64
                    Layout.preferredHeight: 20
                    radius: 3
                    color: {
                        if (source === "Sensor")  return "#a6e3a1";
                        if (source === "Network") return "#89dceb";
                        return "#cba6f7";  // System
                    }
                    Label {
                        anchors.centerIn: parent
                        text: source
                        font.pixelSize: 10
                        font.bold: true
                        color: "#1e1e2e"
                    }
                }

                // Message
                Label {
                    text: message
                    font.family: "Consolas"
                    font.pixelSize: 12
                    color: "#cdd6f4"
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }
        }

        // Scrollbar
        ScrollBar.vertical: ScrollBar {
            active: true
            policy: ScrollBar.AsNeeded
        }
    }
}
