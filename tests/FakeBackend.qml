import QtQuick

// Same shape as Backend, without processes: the window test drives the real
// Main.qml against this, so no launch or poll touches the machine.
QtObject {
    property int modelIndex: 0
    property int agentIndex: 0
    property bool hermesTerminal: true
    property bool localAiRunning: false
    property bool launchEnabled: !(modelIndex < 3 && localAiRunning)
    property string status: localAiRunning && modelIndex < 3 ? "blocked" : ""
    property int modelCount: 4
    property bool launched: false

    function modelLabels() { return ["one", "two", "three", "four"] }
    function launch() { launched = true }
    function checkLocalAi() {}
    function setWindowActive(ignored) {}
}
