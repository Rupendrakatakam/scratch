import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: win
    width: 900
    height: 640
    minimumWidth: 420
    minimumHeight: 280
    visible: true
    title: qsTr("Scratch")
    color: "#0e0e10"

    Material.theme: Material.Dark
    Material.accent: theme.accent
    Material.roundedScale: theme.radius

    property bool helpVisible: false

    // Plain letters (Q, Space, ?) belong to the editor here, so only
    // modifier keys and F1 are bound.
    Shortcut { sequence: "Ctrl+S"; context: Qt.ApplicationShortcut; onActivated: backend.save() }
    Shortcut { sequence: "Ctrl+Q"; context: Qt.ApplicationShortcut; onActivated: Qt.quit() }
    Shortcut { sequence: "F1"; context: Qt.ApplicationShortcut; onActivated: win.helpVisible = !win.helpVisible }

    // Right-to-left languages mirror the window; the Translator sets the
    // application's layout direction.
    Item {
        anchors.fill: parent
        LayoutMirroring.enabled: Qt.application.layoutDirection === Qt.RightToLeft
        LayoutMirroring.childrenInherit: true

        ScrollView {
            id: scroll
            anchors.fill: parent
            anchors.margins: 24
            clip: true

            TextArea {
                id: editor
                text: backend.text
                width: scroll.availableWidth
                wrapMode: TextArea.Wrap
                selectByMouse: true
                focus: true
                color: "#d8dee9"
                font.family: "monospace"
                font.pixelSize: 16
                background: null
                onTextChanged: if (text !== backend.text) backend.text = text
            }
        }

        // A save that failed is said in the window, never swallowed.
        Rectangle {
            id: failure
            visible: backend.status !== ""
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: visible ? 44 : 0
            color: Material.color(Material.Red, Material.Shade900)

            Label {
                anchors.fill: parent
                anchors.leftMargin: 24
                anchors.rightMargin: 24
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
                text: backend.status
                color: "white"
            }
        }

        Rectangle {
            visible: win.helpVisible
            anchors.fill: parent
            color: "#cc000000"

            MouseArea {
                anchors.fill: parent
                onClicked: win.helpVisible = false
            }

            ColumnLayout {
                anchors.centerIn: parent
                spacing: 12

                Label {
                    text: qsTr("Shortcuts")
                    font.pixelSize: 22
                    color: theme.accent
                }

                Repeater {
                    model: [
                        { keys: "Ctrl+S", action: qsTr("Save now") },
                        { keys: "Ctrl+Q", action: qsTr("Quit") },
                        { keys: "F1", action: qsTr("Shortcuts") }
                    ]

                    RowLayout {
                        spacing: 24
                        Label {
                            text: modelData.keys
                            font.family: "monospace"
                            Layout.preferredWidth: 90
                        }
                        Label { text: modelData.action }
                    }
                }

                Label {
                    text: qsTr("Everything is saved as you type.")
                    color: "#7a8299"
                }
            }
        }
    }
}
