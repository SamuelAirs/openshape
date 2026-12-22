// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import OpenShape

// Open... and Import STEP... on the iPhone Duo, where Apple's file picker
// shows no files (and File > Open's picker closed the app; TD-158): the way
// that works there instead, sharing the file to FoldForm from the Files app
// (AppController::openIncomingFile takes it, as it does Mail's attachments).
// Open Files switches to the Files app.
//
// Import STL... has no such way in: FoldForm takes projects and STEP files
// from Share, not an STL (TD-185). For it the card says so, with no Open
// Files button that would lead nowhere, and names what does work.
Rectangle {
    id: overlay

    required property AppController app
    // "project", "step" or "stl": what the person was looking for.
    property string kind: "project"
    // An STL cannot come in on this iPhone at all: nothing to do in Files.
    readonly property bool noWay: kind === "stl"

    function open(what) {
        kind = what
        visible = true
        forceActiveFocus()
    }
    function close() {
        visible = false
    }

    color: "#66000000"
    visible: false
    focus: visible

    Keys.onEscapePressed: close()
    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        onWheel: (wheel) => wheel.accepted = true
    }

    // The card stays clear of the status bar, the side bar and the home
    // indicator (Theme.safe*; zero on the desktop).
    Item {
        id: safeRect
        anchors { fill: parent; topMargin: Theme.safeTop; rightMargin: Theme.safeRight
                  bottomMargin: Theme.safeBottom; leftMargin: Theme.safeLeft }
    }

    Panel {
        anchors.centerIn: safeRect
        opacity: 1
        width: Math.min(safeRect.width - (Theme.compact ? 16 : 32), 480)
        height: content.implicitHeight + 2 * (Theme.compact ? 16 : 24)

        ColumnLayout {
            id: content
            anchors { left: parent.left; right: parent.right; top: parent.top; margins: Theme.compact ? 16 : 24 }
            spacing: 12
            Text {
                objectName: "shareFromFilesTitle"
                Layout.fillWidth: true
                text: overlay.noWay ? "No STL Import on This iPhone Yet" : "Share It from the Files App"
                font.pixelSize: 18
                font.weight: Font.DemiBold
                color: Theme.text
                wrapMode: Text.WordWrap
            }
            Text {
                objectName: "shareFromFilesText"
                Layout.fillWidth: true
                text: overlay.noWay
                      ? "STL files can't be imported on this iPhone yet: its file picker shows no files. Import the STL in FoldForm on an iPad or another iPhone and send that project here, or share the part as a STEP file to FoldForm from the Files app (it opens as a new project)."
                      : overlay.kind === "step"
                      ? "In the Files app, touch and hold the STEP file, tap Share, then FoldForm. It opens here as a new project."
                      : "In the Files app, touch and hold the project, tap Share, then FoldForm. It opens here, and FoldForm keeps a copy in its folder."
                font.pixelSize: 13
                color: Theme.mutedText
                wrapMode: Text.WordWrap
            }
            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 4
                spacing: 8
                Item { Layout.fillWidth: true }
                ActionButton {
                    objectName: "shareFromFilesCancel"
                    text: overlay.noWay ? "OK" : "Cancel"
                    accent: overlay.noWay
                    onClicked: overlay.close()
                }
                ActionButton {
                    objectName: "shareFromFilesOpen"
                    visible: !overlay.noWay
                    text: "Open Files"
                    accent: true
                    onClicked: {
                        overlay.close()
                        overlay.app.openFilesApp()
                    }
                }
            }
        }
    }
}
