import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: win
    width: 480
    height: 560
    minimumWidth: 400
    minimumHeight: 520
    visible: true
    title: "Summon"
    color: theme.background

    Material.theme: theme.light ? Material.Light : Material.Dark
    Material.accent: theme.accent
    Material.background: theme.background
    Material.foreground: theme.foreground

    // Type follows the desktop's text size, live.
    font.pixelSize: theme.textSize
    // Polling stops while the window is inactive, and runs again on focus.
    onActiveChanged: backend.setWindowActive(active)

    readonly property bool rightToLeft: Qt.application.layoutDirection === Qt.RightToLeft

    Shortcut { sequence: "Up"; onActivated: backend.modelIndex = (backend.modelIndex - 1 + backend.modelCount) % backend.modelCount }
    Shortcut { sequence: "Down"; onActivated: backend.modelIndex = (backend.modelIndex + 1) % backend.modelCount }
    Shortcut { sequence: "Left"; onActivated: backend.agentIndex = 0 }
    Shortcut { sequence: "Right"; onActivated: backend.agentIndex = 1 }
    Shortcut { sequence: "T"; onActivated: backend.hermesTerminal = !backend.hermesTerminal }
    Shortcut { sequence: "Space"; enabled: backend.launchEnabled; onActivated: backend.launch() }
    Shortcut { sequence: "?"; onActivated: help.opened ? help.close() : help.open() }
    Shortcut { sequence: "Q"; onActivated: Qt.quit() }

    Item {
        anchors.fill: parent
        LayoutMirroring.enabled: win.rightToLeft
        LayoutMirroring.childrenInherit: true

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 24
            spacing: 8

            Label {
                text: qsTr("Model")
                font.bold: true
            }

            Repeater {
                model: backend.modelCount
                Layout.alignment: Qt.AlignLeft
                delegate: RadioButton {
                    required property int modelData
                    id: modelRadio
                    text: backend.modelLabels()[modelData]
                    checked: modelData === backend.modelIndex
                    onClicked: backend.modelIndex = modelData
                    focusPolicy: Qt.NoFocus
                }
            }

            Label {
                text: qsTr("Agent")
                font.bold: true
                Layout.topMargin: 12
            }

            RowLayout {
                spacing: 16
                RadioButton {
                    id: ompRadio
                    text: qsTr("omp")
                    checked: backend.agentIndex === 0
                    onClicked: backend.agentIndex = 0
                    focusPolicy: Qt.NoFocus
                }
                RadioButton {
                    id: hermesRadio
                    text: qsTr("Hermes")
                    checked: backend.agentIndex === 1
                    onClicked: backend.agentIndex = 1
                    focusPolicy: Qt.NoFocus
                }
            }

            ColumnLayout {
                visible: backend.agentIndex === 1
                spacing: 4
                Layout.alignment: Qt.AlignLeft
                Layout.topMargin: 8

                Label {
                    text: qsTr("Hermes runs in")
                    color: theme.colors.muted || theme.foreground
                }
                RowLayout {
                    spacing: 16
                    Layout.alignment: Qt.AlignLeft
                    RadioButton {
                        id: terminalRadio
                        text: qsTr("Terminal")
                        checked: backend.hermesTerminal
                        onClicked: backend.hermesTerminal = true
                        focusPolicy: Qt.NoFocus
                    }
                    RadioButton {
                        id: desktopRadio
                        text: qsTr("Desktop")
                        checked: !backend.hermesTerminal
                        onClicked: backend.hermesTerminal = false
                        focusPolicy: Qt.NoFocus
                    }
                }
            }

            Item {
                Layout.fillHeight: true
            }

            Label {
                objectName: "status"
                Layout.fillWidth: true
                text: backend.status
                wrapMode: Text.Wrap
                color: theme.colors.muted || theme.foreground
                visible: text !== ""
            }

            Button {
                id: launchButton
                objectName: "launchButton"
                text: qsTr("Launch")
                highlighted: true
                enabled: backend.launchEnabled
                Material.roundedScale: theme.radius
                focusPolicy: Qt.NoFocus
                onClicked: backend.launch()
                contentItem: Label {
                    text: launchButton.text
                    font: launchButton.font
                    color: theme.accentForeground
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }

    Popup {
        id: help
        objectName: "help"
        anchors.centerIn: Overlay.overlay
        modal: true
        focus: true
        padding: 24
        background: Rectangle {
            color: theme.background
            border.color: theme.colors.selection
            radius: theme.radius
        }

        ColumnLayout {
            spacing: 8
            LayoutMirroring.enabled: win.rightToLeft
            LayoutMirroring.childrenInherit: true

            Repeater {
                model: [
                    { keys: "Up / Down", action: qsTr("Change the model") },
                    { keys: "Left / Right", action: qsTr("Change the agent") },
                    { keys: "T", action: qsTr("Hermes: terminal or desktop") },
                    { keys: "Space", action: qsTr("Launch") },
                    { keys: "?", action: qsTr("Show or hide the shortcuts") },
                    { keys: "Q", action: qsTr("Quit") }
                ]
                delegate: RowLayout {
                    required property var modelData
                    spacing: 24

                    Label {
                        Layout.preferredWidth: 96
                        text: modelData.keys
                        color: theme.accent
                        font.bold: true
                    }
                    Label { text: modelData.action }
                }
            }
        }
    }
}
