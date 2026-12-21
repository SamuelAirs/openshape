// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtQuick.Layouts
import OpenShape

ApplicationWindow {
    id: window

    required property AppController app
    // --safe-area (main.cpp): [top, right, bottom, left] in logical px, to
    // try a phone's layout (Dynamic Island, home indicator) on the desktop.
    property var simulatedSafeArea: null
    readonly property bool simulatingSafeArea: simulatedSafeArea !== null && simulatedSafeArea !== undefined
                                               && simulatedSafeArea.length === 4
    // Whether --safe-area shades the insets (off for App Store screenshots,
    // --store-screenshot: the insets stay free, as on the device).
    property bool shadeSafeArea: true
    // Phones and tablets size the window themselves (a phone is narrower
    // than the desktop minimum; Split View makes it narrower still).
    readonly property bool mobile: Qt.platform.os === "ios" || Qt.platform.os === "android"

    width: 1400
    height: 900
    minimumWidth: mobile ? 0 : 720
    minimumHeight: mobile ? 0 : 480
    // The 3D view fills the whole window, under the status bar and the home
    // indicator too; the controls keep out of the safe areas themselves
    // (Theme.inset*). ApplicationWindow's padding would otherwise follow the
    // safe areas (Qt 6.9+) and inset everything.
    topPadding: 0
    bottomPadding: 0
    leftPadding: 0
    rightPadding: 0
    // Shown by main.cpp once it has put the window where it was last time.
    visible: false
    title: (app.dirty ? "• " : "") + app.documentTitle + " — FoldForm"
    color: Theme.background

    property bool closeConfirmed: false
    property var afterSave: null   // action to run once a Save As completes
    property var afterSaveCancelled: null // ...and what to run if it does not
    property bool importAsProject: false // the import dialog makes a new document (from Home)
    // A question the user must answer first: the window's shortcuts wait
    // (Ctrl+N behind "Save changes?" would replace what it is asking about).
    // So do they while a project opens (the loading card).
    readonly property bool modalOpen: unsavedDialog.visible || recoveryOverlay.visible || saveNamePrompt.visible || purchaseOverlay.visible
                                      || app.loading || measureScreen.active

    // ---------------------------------------------------------------- layout
    // The window's size and safe areas drive the layout (Theme.compact,
    // Theme.inset*); both change live (rotation, Split View, a phone that
    // folds or unfolds).
    Binding { target: Theme; property: "windowWidth"; value: window.width }
    Binding { target: Theme; property: "windowHeight"; value: window.height }
    // (Logged with the window's size and safe area: ui/WindowMetricsLog.)
    readonly property bool compactLayout: Theme.compact
    // A cramped touch window that is not a phone (the iPhone Duo's inner
    // display, 951 x 669 points, either way round): the value box docks at
    // an edge instead of floating beside the arrow over the part, and the
    // view never moves to make room for it (the owner on his Duo, 2026-11-03).
    readonly property bool dockChipFirst: Theme.touch && !Theme.compact && Math.min(window.width, window.height) < 720
    // The gap the value box keeps from the controls (interact::kChipPanelGap).
    readonly property real chipPanelGap: 8
    Item {
        // The window's safe-area margins (SafeArea, Qt 6.9+; zero on the desktop).
        id: safeInsets
        anchors.fill: parent
        readonly property real marginTop: window.simulatingSafeArea ? window.simulatedSafeArea[0] : SafeArea.margins.top
        readonly property real marginRight: window.simulatingSafeArea ? window.simulatedSafeArea[1] : SafeArea.margins.right
        readonly property real marginBottom: window.simulatingSafeArea ? window.simulatedSafeArea[2] : SafeArea.margins.bottom
        readonly property real marginLeft: window.simulatingSafeArea ? window.simulatedSafeArea[3] : SafeArea.margins.left
    }
    Binding { target: Theme; property: "safeTop"; value: safeInsets.marginTop }
    Binding { target: Theme; property: "safeRight"; value: safeInsets.marginRight }
    Binding { target: Theme; property: "safeBottom"; value: safeInsets.marginBottom }
    Binding { target: Theme; property: "safeLeft"; value: safeInsets.marginLeft }
    // The sketch's live values, moved out from under a finger, stay inside them too.
    Binding { target: window.app; property: "safeInsets"; value: [Theme.safeTop, Theme.safeRight, Theme.safeBottom, Theme.safeLeft] }
    // Where a sketch started on a face or construction plane frames it: the
    // view between the sketch's controls [top, right, bottom, left]. Compact:
    // below the tool bar, above the hint line over the tool strip; regular:
    // below the tool bar, right of the tool palette, above the hint.
    Binding {
        target: window.app
        property: "frameInsets"
        value: [sketchOverlay.toolbarBottom + 8, Theme.insetRight,
                Theme.compact ? window.height - sketchOverlay.bottomStackTop + 36 : Theme.insetBottom + 40,
                Math.max(Theme.insetLeft, sketchOverlay.paletteRight + 8)]
    }
    // While sketching: the controls over the view, which the live values
    // moved out from under a finger and the loupe keep off.
    Binding {
        target: window.app
        property: "sketchObstacles"
        value: window.app.sketchMode ? window.sketchObstacles() : []
    }
    function sketchObstacles() {
        const items = [topBar, modelButtonPanel, viewButtonPanel, axisTriad, statusColumn]
        const rects = items.filter(item => item.visible).map(item => Qt.rect(item.x, item.y, item.width, item.height))
        return rects.concat(sketchOverlay.controlRects)
    }
    // Touch-sized controls once the app is used by touch (from the start on a tablet).
    Binding { target: Theme; property: "touch"; value: window.app.touchMode }

    // Compact layout: the Model panel slides in behind the Model button, the
    // view buttons open from the View button (one at a time).
    property bool historyOpen: false
    property bool viewMenuOpen: false
    // A new, empty document closes the Model panel. (Not the Model button
    // going away: unfolding a folding phone hides it, and folding again
    // brings the panel back as it was.)
    readonly property bool hasHistory: app.history.length > 0 || app.projectMeasurements.length > 0
    onHasHistoryChanged: if (!hasHistory) historyOpen = false
    onHistoryOpenChanged: if (historyOpen) viewMenuOpen = false
    onViewMenuOpenChanged: {
        if (viewMenuOpen)
            historyOpen = false
        else
            viewport.forceActiveFocus()
    }
    // Compact layout: the top of the tool strip along the bottom edge, and
    // where the things along the bottom edge start (the tool strip; the
    // sketch's tools and actions): the hint, the selection's actions, the
    // value chip and messages stay above it. (From the window's size, not
    // from the strip's position: the regular palette's position depends on
    // the hint's, which would make a loop.)
    readonly property real stripTop: height - Theme.insetBottom - Theme.controlHeight - 2 * Theme.panelPadding
    readonly property real bottomStackTop: app.sketchMode ? sketchOverlay.bottomStackTop : stripTop

    // ---------------------------------------------------------------- viewport
    Viewport {
        id: viewport
        objectName: "viewport"
        anchors.fill: parent
        controller: window.app
        focus: true

        Keys.onPressed: (event) => {
            if (window.app.homeVisible)
                return // the model is hidden: Delete must not remove what cannot be seen
            if (window.app.sketchMode) {
                if (sketchOverlay.handleKey(event))
                    event.accepted = true
                return
            }
            // The Text tool: every character typed (digits too: "3D", "2026")
            // and Backspace go to its words, never to shortcuts or Delete
            // (which would remove the face). The depth, size and angle are
            // typed in their own field (Tab from the words, or tap it).
            if (window.app.operationTakesText) {
                const ctrl = (event.modifiers & Qt.ControlModifier) !== 0
                const alt = (event.modifiers & Qt.AltModifier) !== 0
                // Backspace / Delete with any modifier: with Ctrl (Cmd on a
                // Mac) or Alt they erase the last word.
                if (event.key === Qt.Key_Backspace || event.key === Qt.Key_Delete) {
                    valueChip.eraseText(ctrl || alt)
                    event.accepted = true
                    return
                }
                // Ctrl+Alt is AltGr on Windows ('@', '€', '{' on German or
                // French keyboards): a character for the words, not a shortcut.
                if ((!ctrl || alt) && event.text.length > 0 && event.text.charCodeAt(0) >= 32
                        && event.text.charCodeAt(0) !== 127) {
                    valueChip.typeText(event.text)
                    event.accepted = true
                    return
                }
            }
            // Typing a number while an operation is armed goes straight into
            // the value field (no need to click it first).
            if (window.app.operationActive && window.app.valueLabelVisible && event.text.length === 1
                    && "0123456789.-+(".indexOf(event.text) >= 0
                    && !(event.modifiers & Qt.ControlModifier)) {
                valueChip.beginTyping(event.text)
                event.accepted = true
                return
            }
            if (window.app.handleKey(event.key))
                event.accepted = true
        }
    }

    // ---------------------------------------------------------------- shortcuts
    // Undo, redo and duplicate act on the model: not while Home covers it.
    Shortcut { sequences: [StandardKey.Undo]; enabled: !window.modalOpen && !window.app.homeVisible; onActivated: window.app.undo() }
    // StandardKey.Redo is Ctrl+Y on Windows but Ctrl+Shift+Z elsewhere; accept
    // both everywhere. On Windows the duplicate makes Qt report the match as
    // ambiguous, so handle that signal too.
    Shortcut {
        sequences: [StandardKey.Redo, "Ctrl+Y"]
        enabled: !window.modalOpen && !window.app.homeVisible
        onActivated: window.app.redo()
        onActivatedAmbiguously: window.app.redo()
    }
    Shortcut { sequences: [StandardKey.Save]; enabled: !window.modalOpen; onActivated: window.save() }
    Shortcut { sequences: [StandardKey.SaveAs]; enabled: !window.modalOpen; onActivated: window.saveAs() }
    Shortcut {
        sequences: [StandardKey.Open]
        enabled: !window.modalOpen
        onActivated: window.openProjectChooser()
    }
    Shortcut {
        sequences: [StandardKey.New]
        enabled: !window.modalOpen
        onActivated: window.newProject()
    }
    Shortcut { sequence: "Ctrl+,"; enabled: !window.modalOpen; onActivated: preferencesOverlay.open() }
    // From Home, an import starts a new project (like its Import STEP button).
    Shortcut {
        sequence: "Ctrl+I"
        enabled: !window.modalOpen
        onActivated: window.app.homeVisible ? window.importNewProject() : window.chooseImportFile(false)
    }
    // Keys for the view: never while Home covers it (whatever has the focus),
    // nor while the Text tool takes letters.
    Shortcut {
        sequence: "F"
        enabled: viewport.activeFocus && !window.app.homeVisible && !window.app.operationTakesText
        onActivated: window.app.fitAll()
    }
    Shortcut { sequence: "F1"; enabled: !window.modalOpen; onActivated: helpOverlay.toggle() }
    Shortcut {
        sequence: "B"
        enabled: viewport.activeFocus && !window.app.sketchMode && !window.app.homeVisible && !window.app.operationTakesText
        onActivated: window.app.createBox(20)
    }
    // Duplicate the selected body (the copy is selected, ready to drag away).
    Shortcut { sequence: "Ctrl+D"; enabled: !window.app.sketchMode && !window.app.homeVisible; onActivated: window.app.triggerAction("duplicate") }
    Shortcut {
        sequence: "K"
        enabled: viewport.activeFocus && window.app.canStartSketch && !window.app.homeVisible && !window.app.operationTakesText
        onActivated: window.app.startSketch()
    }

    // After a menu closes, keys go back to the view (B, K, F, typed values;
    // Qt leaves them nowhere after a sub-menu), unless the menu opened a
    // panel that takes them.
    function focusViewUnlessPanel() {
        const panels = [purchaseOverlay, saveNamePrompt, unsavedDialog, shareFromFiles, recoveryOverlay, preferencesOverlay, licensesOverlay, aboutOverlay, helpOverlay, measureScreen, homeScreen]
        for (const panel of panels) {
            if (panel.visible) {
                panel.forceActiveFocus()
                return
            }
        }
        viewport.forceActiveFocus()
    }

    // Opens a file dialog, unless an acceptance run prepared the file it
    // would return (native dialogs cannot be clicked): then `accept` runs
    // with it at once, as the dialog's onAccepted would.
    // File > Open. On an iPhone or iPad it is Home, which lists every project
    // in OpenShape's folder (and recent ones); its Open... still finds files
    // elsewhere with the system picker. That picker closed the app on the
    // iPhone Duo (the owner, 2026-11-02, TD-158), and projects are saved into
    // that folder by name anyway. Home asks about unsaved changes when a
    // project is picked, so nothing is asked here.
    function openProjectChooser() {
        if (app.savesToAppFolder)
            app.homeVisible = true
        else
            confirmDiscard(() => openDialog.open())
    }
    // On the iPhone Duo, whose file picker shows no files, it explains
    // sharing the file from the Files app instead (TD-158). An STL has no
    // such way in yet (FoldForm takes projects and STEP files from Share),
    // so for Import STL the card says that and promises nothing (TD-185).
    function chooseFile(dialog, accept) {
        const prepared = app.takeNextFileChoice()
        if (prepared.toString() !== "")
            accept(prepared)
        else if (!app.filePickerWorks())
            shareFromFiles.open(dialog === importDialog ? "step" : dialog === importStlDialog ? "stl" : "project")
        else
            dialog.open()
    }
    function chooseImportFile(asProject) {
        window.importAsProject = asProject
        chooseFile(importDialog, window.acceptImport)
    }
    // File -> Add Reference Photo...: a picture, at an unknown scale (Set scale in its row).
    function chooseReferencePhoto() {
        const prepared = app.takeNextFileChoice()
        if (prepared.toString() !== "")
            app.addReferenceImage(prepared.toString(), 0, "XY")
        else
            referencePhotoDialog.open()
    }
    function acceptImport(url) {
        if (window.importAsProject)
            app.importStepAsProject(url)
        else
            app.importStep(url)
    }

    function save() {
        if (app.hasProjectPath())
            app.saveProject()
        else
            saveAs()
    }

    // The desktop asks where with a file dialog; an iPhone or iPad only for
    // a name (the project goes into OpenShape's folder: iOS has no save dialog).
    function saveAs() {
        if (app.savesToAppFolder)
            saveNamePrompt.open(app.saveNameSuggestion())
        else
            saveDialog.open()
    }

    // Exports: a file dialog on the desktop; OpenShape's Exports folder on an
    // iPhone or iPad, then the share sheet (a slicer, AirDrop, Mail).
    function exportAs(format, dialog) {
        if (app.savesToAppFolder)
            app.exportToAppFolder(format, shareAnchor())
        else
            dialog.open()
    }

    // Where the share sheet points on an iPad (a popover): the File button,
    // whose menu started it (window coordinates).
    function shareAnchor() {
        return fileButton.mapToItem(null, 0, 0, fileButton.width, fileButton.height)
    }

    // File → Share Project…: the project's file as it is now, so it is saved
    // first (a new project asks for its name, as Save does).
    function shareProject() {
        if (!app.canShare)
            return
        const share = () => window.app.shareProject(window.shareAnchor())
        if (!app.hasProjectPath()) {
            window.afterSave = share
            window.afterSaveCancelled = null
            saveAs()
            return
        }
        if (app.dirty && !app.saveProject())
            return
        share()
    }

    // New project (File → New, Home, Ctrl+N) and Import STEP as a new
    // project (Home): one more project, which the free App Store version
    // offers to unlock first (AppController::gateProject; once unlocked,
    // onProjectAllowed starts it again).
    function newProject() {
        if (!app.gateProject("new"))
            return
        confirmDiscard(() => window.app.newDocument())
    }
    function importNewProject() {
        if (!app.gateProject("import"))
            return
        confirmDiscard(() => window.chooseImportFile(true))
    }

    // Runs `action` now if there are no unsaved changes, otherwise asks
    // first; `cancelled` (optional) runs if the user cancels instead.
    function confirmDiscard(action, cancelled) {
        if (!app.dirty) {
            action()
            return
        }
        unsavedDialog.ask(action, cancelled)
    }

    // A Save As (name prompt or save dialog) has ended: go on with what
    // waited for it, or give that up.
    function finishSaveAs(saved) {
        const action = window.afterSave
        const cancelled = window.afterSaveCancelled
        window.afterSave = null
        window.afterSaveCancelled = null
        if (saved) {
            if (action)
                action()
        } else if (cancelled) {
            cancelled()
        }
    }

    onClosing: (close) => {
        if (app.dirty && !closeConfirmed) {
            close.accepted = false
            // Don't Save: the user lets go of the work, so no recovery copy
            // of it is kept (any other end of the run keeps one).
            confirmDiscard(() => { window.app.discardUnsavedWork(); window.closeConfirmed = true; window.close() })
        }
    }

    // ---------------------------------------------------------------- top bar
    // A regular window too narrow for the whole top bar beside the Model
    // panel (the iPhone Duo's inner display turned tall: 669 pt): the bar
    // drops its title. (Measured with the title, shown or not.)
    readonly property real topBarFullWidth: topBar.width + (topBarTitle.visible ? 0 : topBarTitle.implicitWidth
                                                                                  + topBarTitle.Layout.leftMargin
                                                                                  + topBarTitle.Layout.rightMargin + topRow.spacing)
    readonly property bool topBarTight: !Theme.compact && historyPanel.visible
                                        && topBar.x + topBarFullWidth + Theme.margin > historyPanel.x
    // Where the regular Model panel starts: at the top, or below what still
    // reaches it on the top row there (the top bar; a sketch's toolbar).
    readonly property real modelPanelTop: {
        let top = Theme.insetTop
        const reaches = (item) => item.visible && item.x + item.width + Theme.margin > historyPanel.x
        if (reaches(topBar))
            top = Math.max(top, topBar.y + topBar.height + Theme.margin)
        if (window.app.sketchMode && reaches(sketchOverlay.toolbarItem))
            top = Math.max(top, sketchOverlay.toolbarItem.y + sketchOverlay.toolbarItem.height + Theme.margin)
        return top
    }

    Panel {
        id: topBar
        objectName: "topBar"
        x: Theme.insetLeft
        y: Theme.insetTop
        height: Theme.controlHeight + 2 * Theme.panelPadding
        width: topRow.implicitWidth + 2 * Theme.panelPadding

        RowLayout {
            id: topRow
            anchors.centerIn: parent
            spacing: 4

            Text {
                id: topBarTitle
                objectName: "topBarTitle"
                // A phone needs the room, and so does a window too narrow
                // for the whole bar beside the Model panel.
                visible: !Theme.compact && !window.topBarTight
                text: "FoldForm"
                font.pixelSize: 15
                font.weight: Font.DemiBold
                color: Theme.text
                Layout.leftMargin: 6
                Layout.rightMargin: 8
            }
            ActionButton {
                id: fileButton
                objectName: "fileMenuButton"
                text: "File"
                trailingIconName: "chevronDown"
                onClicked: fileMenu.popup(this, 0, height + 6)
            }
            Separator {}
            ActionButton {
                objectName: "undoButton"
                text: "Undo"
                iconName: "undo"
                iconOnly: Theme.compact // a phone needs the room
                enabled: window.app.canUndo
                // Touch has no tooltip: a message says what was undone.
                onClicked: Theme.touch ? window.app.undoWithFeedback() : window.app.undo()
                ToolTip.visible: hovered && window.app.canUndo && !Theme.touch
                ToolTip.text: "Undo " + window.app.undoText + "  (Ctrl+Z)"
                ToolTip.delay: 500
            }
            ActionButton {
                objectName: "redoButton"
                text: "Redo"
                iconName: "redo"
                iconOnly: Theme.compact
                enabled: window.app.canRedo
                onClicked: Theme.touch ? window.app.redoWithFeedback() : window.app.redo()
                ToolTip.visible: hovered && window.app.canRedo && !Theme.touch
                ToolTip.text: "Redo " + window.app.redoText + "  (Ctrl+Y)"
                ToolTip.delay: 500
            }
            Separator {}
            ActionButton {
                objectName: "measureButton"
                text: "Measure"
                iconName: "ruler"
                iconOnly: true
                implicitWidth: Theme.controlHeight
                onClicked: measureScreen.open()
                ToolTip.visible: hovered && !Theme.touch
                ToolTip.text: "Measure real things"
                ToolTip.delay: 500
            }
            ActionButton {
                objectName: "helpButton"
                text: "Help"
                iconName: "help"
                iconOnly: true
                implicitWidth: Theme.controlHeight
                onClicked: helpOverlay.toggle()
                ToolTip.visible: hovered && !Theme.touch
                ToolTip.text: "How FoldForm works (F1)"
                ToolTip.delay: 500
            }
        }
    }

    AppMenu {
        id: planeMenu
        AppMenuItem { objectName: "planeTop"; iconName: "plane"; text: "Top (XY) — ground"; onTriggered: window.app.startSketch("top") }
        AppMenuItem { objectName: "planeFront"; iconName: "plane"; text: "Front (XZ)"; onTriggered: window.app.startSketch("front") }
        AppMenuItem { objectName: "planeRight"; iconName: "plane"; text: "Right (YZ)"; onTriggered: window.app.startSketch("right") }
    }

    // A shortcut as this platform writes it, for a menu row (none on touch).
    function shortcutLabel(mac, other) {
        return Qt.platform.os === "osx" || Qt.platform.os === "ios" ? mac : other
    }

    AppMenu {
        id: fileMenu
        objectName: "fileMenu"
        onAboutToShow: window.app.refreshRecentFiles() // a file deleted meanwhile drops out
        onClosed: window.focusViewUnlessPanel()
        // Sub-menu entries are made by this delegate: name them for the acceptance run.
        delegate: AppMenuItem { objectName: subMenu ? subMenu.objectName + "Item" : ""; enabled: !subMenu || subMenu.enabled }
        AppMenuItem { objectName: "homeMenuItem"; iconName: "home"; text: "Home"; onTriggered: window.app.homeVisible = true }
        AppMenuSeparator {}
        AppMenuItem {
            objectName: "newMenuItem"
            iconName: "new"
            text: "New"
            shortcutText: window.shortcutLabel("⌘N", "Ctrl+N")
            onTriggered: window.newProject()
        }
        AppMenuItem {
            objectName: "openMenuItem"
            iconName: "open"
            text: "Open…"
            shortcutText: window.shortcutLabel("⌘O", "Ctrl+O")
            onTriggered: window.openProjectChooser()
        }
        AppMenu {
            id: recentMenu
            objectName: "openRecentMenu"
            iconName: "recent"
            minWidth: 340 // room for the folders
            // Only when the File menu closes too: Esc on this sub-menu goes
            // back to the File menu, whose own Esc must still reach it.
            onClosed: if (!fileMenu.opened) window.focusViewUnlessPanel()
            title: "Open Recent"
            enabled: window.app.recentFiles.length > 0
            Instantiator {
                model: window.app.recentFiles
                delegate: AppMenuItem {
                    required property var modelData
                    required property int index
                    objectName: "recentFile_" + index
                    iconName: "file"
                    // (A file name is shown as it is, never as HTML: AppMenuItem.)
                    text: modelData.name
                    detail: modelData.folder
                    onTriggered: {
                        // After the menu has closed: opening rebuilds this list,
                        // and a menu whose item vanishes mid-click stays open.
                        const path = modelData.path
                        Qt.callLater(() => window.confirmDiscard(() => window.app.openRecent(path)))
                    }
                }
                onObjectAdded: (index, object) => recentMenu.insertItem(index, object)
                onObjectRemoved: (index, object) => recentMenu.removeItem(object)
            }
            AppMenuSeparator {}
            AppMenuItem { objectName: "clearRecentFiles"; iconName: "clear"; text: "Clear Recent"; onTriggered: Qt.callLater(window.app.clearRecentFiles) }
        }
        AppMenuItem {
            objectName: "importStepMenuItem"
            iconName: "import"
            text: "Import STEP…"
            shortcutText: window.shortcutLabel("⌘I", "Ctrl+I")
            onTriggered: window.chooseImportFile(false)
        }
        // A photo to model over (doc::ReferenceImage). The desktop only: on an
        // iPhone or iPad photos come from the Measure workspace (the photo
        // library), the file picker being unreliable there (TD-158).
        AppMenuItem {
            objectName: "addReferencePhotoMenuItem"
            readonly property bool available: !window.app.savesToAppFolder
            iconName: "photo"
            text: "Add Reference Photo…"
            visible: available
            enabled: available
            height: available ? implicitHeight : 0
            onTriggered: window.chooseReferencePhoto()
        }
        AppMenuItem {
            objectName: "importStlMenuItem"
            iconName: "import"
            text: "Import STL…"
            onTriggered: window.chooseFile(importStlDialog, url => window.app.importStl(url))
        }
        AppMenuSeparator {}
        AppMenuItem {
            objectName: "saveMenuItem"
            iconName: "save"
            text: "Save"
            shortcutText: window.shortcutLabel("⌘S", "Ctrl+S")
            onTriggered: window.save()
        }
        AppMenuItem {
            objectName: "saveAsMenuItem"
            iconName: "saveAs"
            text: "Save As…"
            shortcutText: window.shortcutLabel("⇧⌘S", "Ctrl+Shift+S")
            onTriggered: window.saveAs()
        }
        // iPhone / iPad: the project file to AirDrop, Mail, the Files app...
        // (no share sheet on the desktop: no gap either).
        AppMenuItem {
            objectName: "shareProjectMenuItem"
            readonly property bool available: window.app.canShare && window.app.savesToAppFolder
            iconName: "share"
            text: "Share Project…"
            visible: available
            enabled: available // the arrow keys skip it where it is hidden
            height: available ? implicitHeight : 0
            onTriggered: window.shareProject()
        }
        AppMenuSeparator {}
        // (No "…" on an iPhone or iPad: the file goes straight into Exports.)
        AppMenuItem {
            objectName: "exportStepMenuItem"
            iconName: "export"
            text: window.app.savesToAppFolder ? "Export STEP" : "Export STEP…"
            enabled: window.app.bodyCount > 0
            onTriggered: window.exportAs("step", stepDialog)
        }
        AppMenuItem {
            objectName: "exportStlMenuItem"
            iconName: "export"
            text: window.app.savesToAppFolder ? "Export STL" : "Export STL…"
            enabled: window.app.bodyCount > 0
            onTriggered: window.exportAs("stl", stlDialog)
        }
        AppMenuItem {
            objectName: "export3mfMenuItem"
            iconName: "export"
            text: window.app.savesToAppFolder ? "Export 3MF" : "Export 3MF…"
            enabled: window.app.bodyCount > 0
            onTriggered: window.exportAs("3mf", threeMfDialog)
        }
        AppMenuSeparator {}
        AppMenuItem {
            objectName: "preferencesMenuItem"
            iconName: "preferences"
            text: "Preferences…"
            shortcutText: window.shortcutLabel("⌘,", "Ctrl+,")
            onTriggered: preferencesOverlay.open()
        }
        AppMenuItem { objectName: "aboutMenuItem"; iconName: "about"; text: "About FoldForm"; onTriggered: aboutOverlay.open() }
    }

    // ---------------------------------------------------------------- create palette
    // Regular windows: a column on the left, centered between the top bar and
    // whatever is at the bottom left (hints, the selection's actions); it
    // scrolls when the window is too short for every tool (touch-sized
    // buttons on a tablet). Compact windows (a phone): a strip along the
    // bottom edge that scrolls sideways. The same buttons either way.
    Panel {
        id: createPanel
        objectName: "createPanel"
        visible: !window.app.sketchMode
        readonly property real minY: topBar.y + topBar.height + Theme.margin
        readonly property real maxBottom: statusColumn.y - Theme.margin
        readonly property real stripWidth: window.width - Theme.insetLeft - Theme.insetRight
        x: Theme.compact ? Theme.insetLeft + Math.max(0, (stripWidth - width) / 2) : Theme.insetLeft
        y: Theme.compact ? window.stripTop : Math.max(minY, Math.min((window.height - height) / 2, maxBottom - height))
        width: Theme.compact ? Math.min(createGrid.implicitWidth + 2 * Theme.panelPadding, stripWidth)
                             : createGrid.implicitWidth + 2 * Theme.panelPadding
        height: Theme.compact ? Theme.controlHeight + 2 * Theme.panelPadding
                              : Math.min(createGrid.implicitHeight + 2 * Theme.panelPadding, maxBottom - minY)

        Flickable {
            id: createScroll
            objectName: "createScroll"
            anchors { fill: parent; margins: Theme.panelPadding }
            contentWidth: Theme.compact ? createGrid.implicitWidth : width
            contentHeight: Theme.compact ? height : createGrid.implicitHeight
            clip: true
            interactive: Theme.compact ? contentWidth > width : contentHeight > height
            flickableDirection: Theme.compact ? Flickable.HorizontalFlick : Flickable.VerticalFlick
            boundsBehavior: Flickable.StopAtBounds

        GridLayout {
            id: createGrid
            // One column, or one row in the compact strip.
            flow: Theme.compact ? GridLayout.LeftToRight : GridLayout.TopToBottom
            width: Theme.compact ? implicitWidth : createScroll.width
            height: Theme.compact ? createScroll.height : implicitHeight
            rowSpacing: 4
            columnSpacing: 4
            SectionLabel { text: "Create"; visible: !Theme.compact }
            ActionButton {
                objectName: "tool_box"
                text: "Box"
                iconName: "box"
                alignLeft: !Theme.compact
                Layout.fillWidth: !Theme.compact
                onClicked: window.app.createBox(20)
                ToolTip.visible: hovered && !Theme.touch
                ToolTip.text: "Add a 20 mm cube (B). Push and pull its faces to shape it."
                ToolTip.delay: 500
            }
            ActionButton {
                id: sketchButton
                objectName: "sketchButton"
                text: "Sketch"
                iconName: "sketch"
                alignLeft: !Theme.compact
                Layout.fillWidth: !Theme.compact
                enabled: window.app.canStartSketch
                // On a selected face: sketch right there. Otherwise pick an
                // origin plane (beside the button, or above the compact strip).
                onClicked: {
                    if (window.app.faceSelected())
                        window.app.startSketch()
                    else if (Theme.compact)
                        planeMenu.popup(this, 0, -planeMenu.implicitHeight - 6)
                    else
                        planeMenu.popup(this, width + 6, 0)
                }
                ToolTip.visible: hovered && !planeMenu.visible && !Theme.touch
                ToolTip.text: "Sketch on the selected flat face, or on an origin plane (K = ground)."
                ToolTip.delay: 500
            }
            ActionButton {
                objectName: "tool_loft"
                text: "Loft"
                iconName: "loft"
                alignLeft: !Theme.compact
                Layout.fillWidth: !Theme.compact
                // With profiles on different planes selected: loft them;
                // otherwise it says what to select (runTool).
                onClicked: { window.app.runTool("loft"); viewport.forceActiveFocus() }
                ToolTip.visible: hovered && !Theme.touch
                ToolTip.text: "Join closed profiles on different planes into a solid, in the order you select them (Shift adds)."
                ToolTip.delay: 500
            }

            // Tools that act on a selection: with a fitting selection they run,
            // otherwise they say what to select (no hidden gestures to learn).
            SectionLabel { text: "Modify"; Layout.topMargin: 6; visible: !Theme.compact }
            Separator { visible: Theme.compact }
            Repeater {
                model: [
                    { id: "pushpull", label: "Push/Pull", tip: "Move a flat face: select it, drag the arrow or type a distance." },
                    { id: "fillet", label: "Fillet", tip: "Round edges: select them, drag or type the radius." },
                    { id: "chamfer", label: "Chamfer", tip: "Bevel edges: select them, drag or type the size." },
                    { id: "shell", label: "Shell", tip: "Hollow a body through the selected face(s)." },
                    { id: "offset", label: "Offset", tip: "Move a face with its neighbours following; a hole or shaft takes its new diameter (e.g. print tolerance)." },
                    { id: "hole", label: "Hole", tip: "Drill holes for screws into a flat face: click where each goes (snaps to the center and edge middles), type X / Y, pick M2-M6 and the fit, add a counterbore or countersink." },
                    { id: "text", label: "Text", tip: "Raise text from a flat face or cut it in: select the face, type the words, click where they go; drag the arrow out (emboss) or in (deboss)." },
                    { id: "move", label: "Move", tip: "Move a body along X, Y or Z." },
                    { id: "rotate", label: "Rotate", tip: "Turn a body about X, Y or Z, or about an edge or construction axis you click: drag a ring (15° steps, Alt for 1°) or type an angle." },
                    { id: "mirror", label: "Mirror", tip: "Add a body's mirror image across a flat face, a construction plane or an origin plane." },
                    { id: "pattern", label: "Pattern", tip: "Repeat a body in a row or around an axis (holes, shafts and construction axes work as axes)." },
                    { id: "align", label: "Align", tip: "Put a face or edge of one body against a face or edge of another, a construction axis or plane, an origin axis or plane, or the origin (or lay a face on the ground)." }
                ]
                delegate: ActionButton {
                    required property var modelData
                    objectName: "tool_" + modelData.id
                    text: modelData.label
                    iconName: modelData.id
                    alignLeft: !Theme.compact
                    Layout.fillWidth: !Theme.compact
                    onClicked: { window.app.runTool(modelData.id); viewport.forceActiveFocus() }
                    // Touch has no hover: tapped without a fitting selection, a
                    // tool says what to select instead (runTool).
                    ToolTip.visible: hovered && !Theme.touch
                    ToolTip.text: modelData.tip
                    ToolTip.delay: 500
                }
            }
            SectionLabel { text: "Combine"; Layout.topMargin: 6; visible: !Theme.compact }
            Separator { visible: Theme.compact }
            Repeater {
                model: [
                    { id: "union", label: "Union", tip: "Join two or more bodies into one." },
                    { id: "subtract", label: "Subtract", tip: "Cut the other bodies away from the first one selected." },
                    { id: "intersect", label: "Intersect", tip: "Keep only the volume the bodies share." }
                ]
                delegate: ActionButton {
                    required property var modelData
                    objectName: "tool_" + modelData.id
                    text: modelData.label
                    iconName: modelData.id
                    alignLeft: !Theme.compact
                    Layout.fillWidth: !Theme.compact
                    onClicked: { window.app.runTool(modelData.id); viewport.forceActiveFocus() }
                    ToolTip.visible: hovered && !Theme.touch
                    ToolTip.text: modelData.tip + " Select bodies by double-clicking (Shift adds), or in the Model panel."
                    ToolTip.delay: 500
                }
            }
            // Reference geometry to model against: rotate about an axis,
            // pattern around it, mirror across a plane, sketch on it.
            SectionLabel { text: "Construct"; Layout.topMargin: 6; visible: !Theme.compact }
            Separator { visible: Theme.compact }
            Repeater {
                model: [
                    { id: "axis", label: "Axis", tip: "A construction axis through a hole or shaft, along an edge, through two corners, or parallel to X, Y or Z through a corner." },
                    { id: "plane", label: "Plane", tip: "A construction plane offset from a flat face or an origin plane, through an edge at an angle to a face, or midway between two faces." }
                ]
                delegate: ActionButton {
                    required property var modelData
                    objectName: "tool_" + modelData.id
                    text: modelData.label
                    iconName: modelData.id
                    alignLeft: !Theme.compact
                    Layout.fillWidth: !Theme.compact
                    onClicked: { window.app.runTool(modelData.id); viewport.forceActiveFocus() }
                    ToolTip.visible: hovered && !Theme.touch
                    ToolTip.text: modelData.tip
                    ToolTip.delay: 500
                }
            }
        }
        }
        // More tools below or above (right or left in the strip): an arrow
        // at that edge says "scroll", and a tap scrolls.
        ScrollHint {
            objectName: "createScrollMore"
            flickable: createScroll
            horizontal: Theme.compact
            radius: 12
            anchors { right: parent.right; bottom: parent.bottom; margins: 1 }
            width: horizontal ? 32 : parent.width - 2
            height: horizontal ? parent.height - 2 : 28
        }
        ScrollHint {
            objectName: "createScrollBack"
            flickable: createScroll
            forward: false
            horizontal: Theme.compact
            radius: 12
            anchors { left: parent.left; top: parent.top; margins: 1 }
            width: horizontal ? 32 : parent.width - 2
            height: horizontal ? parent.height - 2 : 28
        }
    }

    // ---------------------------------------------------------------- compact: Model and View buttons
    // Top right in a compact window; below the top bar when the window is too
    // narrow for both on one row.
    readonly property real rightColumnY: topBar.x + topBar.width + 8 > window.width - Theme.insetRight - modelButtonPanel.width
                                         ? topBar.y + topBar.height + 8 : Theme.insetTop
    Panel {
        id: modelButtonPanel
        objectName: "modelButtonPanel"
        visible: Theme.compact && window.hasHistory
        x: window.width - Theme.insetRight - width
        y: window.rightColumnY
        width: modelButton.implicitWidth + 2 * Theme.panelPadding
        height: Theme.controlHeight + 2 * Theme.panelPadding
        ActionButton {
            id: modelButton
            objectName: "modelPanelButton"
            anchors.centerIn: parent
            text: "Model"
            checked: window.historyOpen
            onClicked: window.historyOpen = !window.historyOpen
        }
    }
    Panel {
        id: viewButtonPanel
        objectName: "viewButtonPanel"
        visible: Theme.compact
        x: window.width - Theme.insetRight - width
        y: modelButtonPanel.visible ? modelButtonPanel.y + modelButtonPanel.height + 8 : window.rightColumnY
        width: Math.max(viewMenuButton.implicitWidth, modelButton.implicitWidth) + 2 * Theme.panelPadding
        height: Theme.controlHeight + 2 * Theme.panelPadding
        ActionButton {
            id: viewMenuButton
            objectName: "viewMenuButton"
            anchors.centerIn: parent
            width: parent.width - 2 * Theme.panelPadding
            text: "View"
            checked: window.viewMenuOpen
            onClicked: window.viewMenuOpen = !window.viewMenuOpen
        }
    }

    // ---------------------------------------------------------------- model history
    // Regular windows: top right, always there once the model has steps.
    // Compact windows: slides in from the right edge behind the Model button.
    HistoryPanel {
        id: historyPanel
        objectName: "historyPanel"
        app: window.app
        // A regular window's: over a sketch's size and constraint marks (the
        // overlay comes later), which would otherwise show through its rows.
        z: Theme.compact ? 3 : 1
        width: Theme.compact ? Math.min(320, window.width - Theme.insetLeft - Theme.insetRight) : 290
        x: Theme.compact && !window.historyOpen ? window.width + 8 : window.width - Theme.insetRight - width
        y: Theme.compact ? modelButtonPanel.y + modelButtonPanel.height + 8 : window.modelPanelTop
        visible: window.hasHistory && (!Theme.compact || window.historyOpen || x < window.width)
        // A regular window's ends above the view cube when the two share the
        // right edge (a short window: the Duo's inner display), and above a
        // phone's keypad while a step's number is typed there.
        readonly property bool overCube: axisTriad.x < x + width && axisTriad.x + axisTriad.width > x
        maximumHeight: Math.min(Theme.compact ? window.bottomStackTop - 8 - y
                                              : Math.min(window.height - Theme.insetBottom - 80, overCube ? axisTriad.y - Theme.margin : Infinity) - y,
                                keypad.visible && keypad.docked ? keypad.y - 8 - y : Infinity)
        keypad: keypad
        onFinished: viewport.forceActiveFocus()
        onCloseRequested: window.historyOpen = false
        Behavior on x {
            enabled: Theme.compact
            NumberAnimation { duration: 180; easing.type: Easing.OutCubic }
        }
    }

    // ---------------------------------------------------------------- view controls
    AxisTriad {
        id: axisTriad
        objectName: "axisTriad"
        app: window.app
        // Above the view buttons; in a compact window under the View button.
        x: Theme.compact ? window.width - Theme.insetRight - width : viewPanel.x + viewPanel.width - width
        y: Theme.compact ? viewButtonPanel.y + viewButtonPanel.height + 8 : viewPanel.y - 8 - height
    }

    // A tap outside the compact View menu closes it (and does nothing else).
    // The menu is above everything while open (the value chip included: the
    // user asked for it, and any choice closes it).
    MouseArea {
        anchors.fill: parent
        z: 7
        visible: Theme.compact && window.viewMenuOpen
        acceptedButtons: Qt.AllButtons
        onPressed: window.viewMenuOpen = false
        onWheel: (wheel) => wheel.accepted = true
    }

    // Regular windows: a row at the bottom right. Compact windows: the same
    // buttons in a menu that opens from the View button (in columns when the
    // window is short).
    Panel {
        id: viewPanel
        objectName: "viewPanel"
        z: Theme.compact ? 7 : 0
        visible: !Theme.compact || window.viewMenuOpen
        readonly property real menuTop: viewButtonPanel.y + viewButtonPanel.height + 6
        x: window.width - Theme.insetRight - width
        y: Theme.compact ? menuTop : window.height - Theme.insetBottom - height
        width: viewRow.implicitWidth + 2 * Theme.panelPadding
        height: Theme.compact ? viewRow.implicitHeight + 2 * Theme.panelPadding : Theme.controlHeight + 2 * Theme.panelPadding

        function picked() {
            if (Theme.compact)
                window.viewMenuOpen = false
        }

        GridLayout {
            id: viewRow
            anchors.centerIn: parent
            flow: Theme.compact ? GridLayout.TopToBottom : GridLayout.LeftToRight
            // As many rows as fit below the View button (a phone in landscape
            // gets two columns).
            rows: Theme.compact ? Math.max(1, Math.floor((window.height - Theme.insetBottom - viewPanel.menuTop
                                                          - 2 * Theme.panelPadding + 2) / (Theme.controlHeight + 2)))
                                : 1
            rowSpacing: 2
            columnSpacing: 2
            ActionButton { objectName: "viewFit"; text: "Fit"; Layout.fillWidth: true; onClicked: { window.app.fitAll(); viewPanel.picked() } }
            Separator { visible: !Theme.compact }
            ActionButton { objectName: "viewIso"; text: "Iso"; Layout.fillWidth: true; onClicked: { window.app.setView("iso"); viewPanel.picked() } }
            ActionButton { objectName: "viewTop"; text: "Top"; Layout.fillWidth: true; onClicked: { window.app.setView("top"); viewPanel.picked() } }
            ActionButton { objectName: "viewFront"; text: "Front"; Layout.fillWidth: true; onClicked: { window.app.setView("front"); viewPanel.picked() } }
            ActionButton { objectName: "viewRight"; text: "Right"; Layout.fillWidth: true; onClicked: { window.app.setView("right"); viewPanel.picked() } }
            Separator { visible: !Theme.compact }
            ActionButton {
                objectName: "viewProjection"
                Layout.fillWidth: true
                text: window.app.perspective ? "Perspective" : "Orthographic"
                onClicked: { window.app.togglePerspective(); viewPanel.picked() }
            }
            // 1:1: the model at its real size on the glass (docs/MEASURE.md);
            // any zoom turns it off.
            ActionButton {
                objectName: "viewActualSize"
                Layout.fillWidth: true
                text: Theme.compact ? "Actual size 1:1" : "1:1"
                checked: window.app.actualSize
                onClicked: { window.app.toggleActualSize(); viewPanel.picked() }
                ToolTip.visible: hovered && !Theme.touch
                ToolTip.text: "Actual size: 1 mm of the model is 1 mm on the screen, to compare or trace a real part laid on it. Zooming turns it off."
                ToolTip.delay: 500
            }
            Separator { visible: !Theme.compact }
            ActionButton {
                id: penButton
                objectName: "penModeButton"
                Layout.fillWidth: true
                visible: window.app.touchMode || window.app.penMode
                text: Theme.compact ? (window.app.penMode ? "Pen: on" : "Pen: off") : "Pen"
                checked: window.app.penMode
                onClicked: { window.app.penMode = !window.app.penMode; viewPanel.picked() }
                ToolTip.visible: hovered && !Theme.touch
                ToolTip.text: "Pen mode: the pen selects and draws, fingers only move the view (a resting hand does nothing)."
                ToolTip.delay: 500
            }
            Separator { visible: penButton.visible && !Theme.compact }
            ActionButton {
                objectName: "viewUnit"
                Layout.fillWidth: true
                text: Theme.compact ? "Unit: " + window.app.displayUnit : window.app.displayUnit
                onClicked: { window.app.setDisplayUnit(window.app.displayUnit === "mm" ? "in" : "mm"); viewPanel.picked() }
                ToolTip.visible: hovered && !Theme.touch
                ToolTip.text: "Display unit. You can always type any unit, e.g. 1in or 25mm."
                ToolTip.delay: 500
            }
        }
    }

    // ---------------------------------------------------------------- status / hints
    // Regular windows: bottom left, beside the view buttons; above them when
    // the window is too narrow for both (e.g. an iPad in portrait). Compact
    // windows: across the window, above the tool strip.
    Column {
        id: statusColumn
        objectName: "statusColumn"
        readonly property bool stacked: viewPanel.x < window.width / 2
            || (selectionBar.visible && Theme.insetLeft + selectionBar.width + Theme.margin > viewPanel.x)
        readonly property real fullWidth: window.width - Theme.insetLeft - Theme.insetRight
        x: Theme.insetLeft
        y: Theme.compact ? window.bottomStackTop - 8 - height
                         : (stacked ? viewPanel.y - Theme.margin : window.height - Theme.insetBottom) - height
        width: Theme.compact ? fullWidth : implicitWidth
        spacing: 6

        // What is selected and what can be done with it when there is no
        // manipulator (e.g. two bodies: Union / Subtract / Intersect). With a
        // manipulator, the same actions sit in the value chip instead. In a
        // compact window the row scrolls sideways.
        Panel {
            id: selectionBar
            objectName: "selectionActions"
            visible: !window.app.sketchMode && window.app.contextActions.length > 0
                     && (!window.app.operationActive || !window.app.valueLabelVisible)
            width: selectionScroll.implicitWidth + 2 * Theme.panelPadding
            height: Theme.controlHeight + 2 * Theme.panelPadding
            ScrollRow {
                id: selectionScroll
                anchors.centerIn: parent
                maximumWidth: Theme.compact ? statusColumn.fullWidth - 2 * Theme.panelPadding : Infinity
                RowLayout {
                    id: selectionActionRow
                    spacing: 4
                    Text {
                        visible: window.app.selectionSummary.length > 0
                        text: window.app.selectionSummary
                        textFormat: Text.PlainText // may name bodies
                        color: Theme.text
                        font.pixelSize: 13
                        leftPadding: 8
                        rightPadding: 4
                    }
                    Separator { visible: window.app.selectionSummary.length > 0 }
                    Repeater {
                        model: window.app.contextActions
                        delegate: ActionButton {
                            required property var modelData
                            objectName: "barAction_" + modelData.id
                            text: modelData.label
                            checked: modelData.active
                            compact: true
                            onClicked: {
                                // Triggering rebuilds this list and destroys this
                                // button (and its context): capture first.
                                const app = window.app
                                const id = modelData.id
                                const view = viewport
                                app.triggerAction(id)
                                view.forceActiveFocus()
                            }
                        }
                    }
                }
            }
        }

        // The selection alone, while a manipulator's value chip has the actions.
        Panel {
            visible: window.app.selectionSummary.length > 0 && !selectionBar.visible
            width: Theme.compact ? Math.min(summaryText.implicitWidth + 28, statusColumn.fullWidth) : summaryText.implicitWidth + 28
            height: 34
            Text {
                id: summaryText
                anchors.centerIn: parent
                width: Math.min(implicitWidth, parent.width - 16)
                elide: Text.ElideRight
                text: window.app.selectionSummary
                textFormat: Text.PlainText
                color: Theme.text
                font.pixelSize: 13
            }
        }
        // 1:1 is on: says so quietly (and whether the scale is only estimated).
        Text {
            objectName: "actualSizeStatus"
            visible: window.app.actualSize
            text: window.app.screenScaleCalibrated ? "Actual size"
                                                   : "Actual size (estimated: check the scale with a card in Measure)"
            textFormat: Text.PlainText
            color: Theme.mutedText
            font.pixelSize: 12
            font.italic: true
            leftPadding: 4
            width: Math.min(implicitWidth, Theme.compact ? statusColumn.fullWidth
                                                         : (statusColumn.stacked ? axisTriad.x : viewPanel.x) - 2 * Theme.margin)
            elide: Text.ElideRight
        }
        Text {
            // What to do next. Regular windows: wraps instead of running under
            // the view buttons or the axis marker. Compact windows: one short
            // line (the hint's first part); a tap shows all of it.
            id: hintLine
            objectName: "hintText"
            readonly property string full: window.hintText()
            readonly property string brief: full.split(" · ")[0]
            property bool expanded: false
            readonly property bool oneLine: Theme.compact && !expanded
            onFullChanged: expanded = false
            width: Theme.compact ? statusColumn.fullWidth : (statusColumn.stacked ? axisTriad.x : viewPanel.x) - 2 * Theme.margin
            text: oneLine ? brief + (brief.length < full.length ? " …" : "") : full
            textFormat: Text.PlainText
            color: window.operationRefused() ? Theme.error : Theme.mutedText
            font.pixelSize: 12
            leftPadding: 4
            wrapMode: Text.WordWrap
            maximumLineCount: oneLine ? 1 : 1000
            elide: oneLine ? Text.ElideRight : Text.ElideNone
            MouseArea {
                objectName: "hintMore"
                // Over the words only: the rest of the line is the model's.
                anchors { left: parent.left; top: parent.top; bottom: parent.bottom }
                width: Math.min(parent.width, parent.contentWidth + parent.leftPadding + 12)
                enabled: Theme.compact && hintLine.brief.length < hintLine.full.length
                onClicked: hintLine.expanded = !hintLine.expanded
            }
        }
    }

    // An operation without a value chip (Mirror) that cannot be applied says
    // why here; the chip shows its own errors.
    // An operation with a chip that cannot be applied says why here too:
    // never "✓ applies" beside a disabled ✓.
    // ---------------------------------------------------------------- Measure
    // A value box's ruler (the value chip's, a sketch dimension editor's)
    // opens Measure for a "length" or "angle"; the measured text comes back
    // to that box through useMeasuredValue (docs/MEASURE.md).
    property var measureTarget: null // { box: "value" } or { box: "dimension", id }
    property string measureKind: ""  // what was asked for last
    property int measureRequests: 0  // how often (the acceptance run checks it)
    function openMeasure(kind, target) {
        window.measureTarget = target !== undefined ? target : ({ box: "value" })
        window.measureKind = kind
        window.measureRequests += 1
        if (typeof measureScreen !== "undefined")
            measureScreen.openFor(kind)
    }
    // The measured value (as the value boxes read it: "35mm", "37.5°") into
    // the box that asked, as if typed: the preview follows, and the user
    // still confirms with ✓ or Enter. True when a box took it.
    function useMeasuredValue(text) {
        const target = window.measureTarget
        window.measureTarget = null
        if (target && target.box === "dimension" && window.app.sketchMode)
            return sketchOverlay.useMeasuredDimension(target.id, text)
        if (window.app.operationActive) {
            valueChip.useMeasuredValue(text)
            return true
        }
        return false
    }

    function operationRefused() {
        return !app.sketchMode && app.operationActive && app.operationError.length > 0
               && (!app.valueLabelVisible || !app.operationCanCommit)
    }

    // Mirror / Pattern will make separate bodies (chosen, or because the
    // copies would not touch the body).
    function separateCopies() {
        return app.contextActions.some(a => a.id === "separate" && a.active)
    }

    // What to do next, worded for the input in use: in the touch layout taps,
    // the on-screen ✓ / ✕ and two-finger gestures instead of clicks, Enter,
    // Esc, Shift and the scroll wheel (AppController::touchWording).
    function hintText() {
        const text = mouseHintText()
        return app.touchMode ? app.touchWording(text) : text
    }

    function mouseHintText() {
        if (app.sketchMode)
            return app.sketchHint
        if (operationRefused())
            return app.operationError
        if (app.operationPrompt.length > 0)
            return app.operationPrompt
        if (app.operationActive && app.operationTitle === "Align")
            return "Drag the arrow or type an offset · Flip turns it around · click another face, edge or axis line to re-aim · Enter applies"
        // The Axis and Plane tools once their picks are made (their prompts come first).
        if (app.operationActive && app.operationTitle === "Plane" && app.operationValueLabel === "Distance")
            return "Drag the arrow or type the distance · click another flat face or choose a plane to start from it · Enter applies"
        if (app.operationActive && app.operationTitle === "Plane" && app.operationValueLabel === "Angle")
            return "Type the angle to the face · click another flat face along the edge to measure from it · Enter applies"
        if (app.operationActive && (app.operationTitle === "Plane" || app.operationTitle === "Axis"))
            return "Enter or Apply adds it (so does clicking empty space) · click another edge or face to re-aim it · Esc goes back a pick"
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationValueLabel === "Draft")
            return "Type the draft angle: positive narrows the walls away from the sketch, negative widens them · "
                 + "the arrow (or Draft again) goes back to the distance · Enter applies"
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationValueLabel === "Thickness")
            return "Drag the arrow or type the total thickness (half on each side of the sketch) · Enter applies"
        // A sketch on a face: out of the body adds material, into it cuts.
        if (app.operationActive && app.operationTitle === "Extrude" && !app.operationHasValue && app.operationOnBody)
            return "Drag the arrow out of the body to add material, into it to cut · or type a distance (negative cuts) · "
                 + "Shift-click adds profiles"
        if (app.operationActive && app.operationTitle === "Extrude" && !app.operationHasValue)
            return "Drag the arrow or type a distance · \"Up to face\" ends it on a face you click · Shift-click adds profiles"
        // What each mode does, and only the ways out that really change it:
        // on a face sketch Flip or the other mode turns it round, and an
        // automatic Join cuts once the arrow goes into the body (a chosen
        // Join stays a join). A sketch on no body cuts or joins the body it
        // goes into: New body keeps it apart.
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationMode === "cut" && app.operationOnBody)
            return "Cuts it out of the body · Flip or Join turns it outward to add material instead · Enter applies"
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationMode === "cut")
            return "Cuts it out of the body it goes into · New body makes a separate body instead · Enter applies"
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationMode === "join"
            && app.operationOnBody && !app.operationModeChosen)
            return "Adds it to the body · drag the arrow into the body to cut instead · Enter applies"
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationMode === "join" && app.operationOnBody)
            return "Adds it to the body · Flip or Cut cuts into it instead · Enter applies"
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationMode === "join")
            return "Adds it to the body it touches · New body makes a separate body instead · Enter applies"
        if (app.operationActive && app.operationTitle === "Extrude" && app.operationOnBody)
            return "Makes a new body · Join adds it to the body, Cut cuts it out · Enter applies"
        // Loft: profiles on several planes, joined in the order selected.
        if (app.operationActive && app.operationTitle === "Loft")
            return "Enter or Apply makes the loft · Straight goes straight from each profile to the next · "
                 + "Shift-click another profile to add it (the order counts) or to take it out"
        if (!app.operationActive && app.contextActions.some(a => a.id === "loft"))
            return "Loft joins these profiles in the order you selected them · Shift-click another profile to add it · "
                 + "Esc clears the selection"
        // An empty model's hints, unless a tool is already at work (e.g. the
        // first extrusion, whose own hints come below).
        if (!app.operationActive && app.bodyCount === 0 && app.sketchCount > 0)
            return "Click inside a closed sketch shape to extrude it · double-click it to edit the sketch"
        if (!app.operationActive && app.bodyCount === 0)
            return "Add a box, start a sketch, or import a STEP file (Ctrl+I)."
        if (app.operationActive && app.operationTitle === "Hole")
            return "Click to add holes (they snap to the center and edge middles and line up with each other) · "
                 + "X / Y (Tab) type the current hole's position · click a hole to pick it (Remove hole drops it) · Enter applies"
        if (app.operationActive && app.operationTitle === "Text")
            return "Click the face to move the text (it snaps to the center and edge middles) · drag the arrow out to raise it, "
                 + "in to cut it · Depth, Size or Angle, then type its value · Size is the capital letters' height · Enter applies"
        if (app.operationActive && app.operationTitle.startsWith("Counterbore"))
            return "Pick the screw size, or type the diameter · click the arrow into the hole to type the depth · Enter applies"
        if (app.operationActive && app.operationTitle.startsWith("Countersink"))
            return "Pick the screw size (90° heads), or drag the arrow / type the diameter at the surface · Enter applies"
        if (app.operationActive && app.operationTitle.startsWith("Heat-set insert"))
            return "Pick the insert size · drag the arrow or type the pilot hole's depth · Enter applies"
        // Mirror and Pattern join copies that touch the body; copies apart
        // from it and from each other become separate bodies (the toggle
        // shows and overrides it).
        // Before the general hint: a pattern previews with a value at once.
        if (app.operationActive && app.operationTitle === "Mirror" && separateCopies())
            return "Enter or Apply mirrors it as a separate body · click another flat face or choose a plane to change it · "
                 + "turn Separate bodies off to join the image to the body"
        if (app.operationActive && app.operationTitle === "Mirror")
            return "Enter or Apply mirrors it into the body · click another flat face or choose a plane to change it · "
                 + "Separate bodies keeps the image as its own body"
        if (app.operationActive && app.operationTitle === "Pattern" && separateCopies())
            return "Drag the arrow or type the spacing (angle when circular) · click an edge or hole to set the direction · "
                 + "each copy becomes a separate body (turn Separate bodies off to join them) · Enter applies"
        if (app.operationActive && app.operationTitle === "Pattern")
            return "Drag the arrow or type the spacing (angle when circular) · click an edge or hole to set the direction · "
                 + "Separate bodies makes each copy a body · Enter applies"
        if (app.operationActive && app.operationHasValue)
            return "Enter to apply · Esc to cancel · click elsewhere to apply and continue"
        if (app.operationActive && app.operationTitle === "Move" && app.contextActions.some(a => a.id === "split"))
            return "This body is in separate pieces: Split into bodies makes each piece a body · drag an arrow to move it"
        if (app.operationActive && app.operationTitle === "Move")
            return "Drag an arrow or type a distance · Duplicate (Ctrl+D) makes a copy to drag away · "
                 + "Shift+double-click another body to combine them"
        if (app.operationActive && app.operationTitle === "Rotate")
            return "Drag a ring (15° steps, Alt for 1°) or type an angle · click an edge or hole to turn about it, "
                 + "a corner or circle to move the pivot · Enter applies"
        if (app.operationActive && app.operationTitle === "Push/Pull" && app.operationValueLabel !== "Distance")
            return "Drag the arrow or type the new " + app.operationValueLabel.toLowerCase()
                 + " · +5 or -5 changes it by that much · Enter applies"
        if (app.operationActive && app.operationTitle === "Offset")
            return "Drag the arrow or type the new value · Enter applies · Delete removes the face instead"
        if (app.operationActive && (app.operationTitle === "Fillet" || app.operationTitle === "Chamfer"))
            return "Drag the arrow, or just type a value · Shift-click to add more edges"
        if (app.operationActive && app.operationTitle === "Shell")
            return "Type the wall thickness · Shift-click to open more faces"
        // Push/Pull by a distance: one face without an opposite one, or several faces.
        if (app.operationActive && app.operationTitle === "Push/Pull")
            return "Drag the arrow or type a distance: out adds material, in cuts · "
                 + "Shift-click a face to add or take it out · Enter applies"
        if (app.operationActive)
            return "Drag the arrow, or just type a value"
        if (app.hasSelection && app.contextActions.length > 0)
            return "Choose an action above · Esc clears the selection"
        return "Click a face to push/pull, an edge to round it · double-click selects the body · "
             + "drag to orbit · Shift/middle-drag to pan · scroll to zoom"
    }

    // ---------------------------------------------------------------- empty state
    Column {
        objectName: "emptyState"
        anchors.centerIn: parent
        spacing: 14
        // (Not over a reference photo either: it is there to be modeled over.)
        visible: window.app.bodyCount === 0 && window.app.sketchCount === 0 && !window.app.sketchMode && !window.app.homeVisible
                 && !window.app.history.some(row => row.kind === "reference")
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Start with a shape"
            font.pixelSize: 22
            font.weight: Font.Medium
            color: Theme.text
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            width: Math.min(implicitWidth, window.width - Theme.insetLeft - Theme.insetRight)
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: "Pull faces, round edges, or sketch a profile and extrude it."
            font.pixelSize: 14
            color: Theme.mutedText
        }
        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 10
            ActionButton {
                objectName: "emptyAddBox"
                text: "Add a box"
                accent: true
                onClicked: window.app.createBox(20)
            }
            ActionButton {
                objectName: "emptyStartSketch"
                text: "Start a sketch"
                onClicked: window.app.startSketch()
            }
        }
    }

    // ---------------------------------------------------------------- sketch mode
    SketchOverlay {
        id: sketchOverlay
        objectName: "sketchOverlay"
        anchors.fill: parent
        app: window.app
        viewportItem: viewport
        visible: window.app.sketchMode
        // Room on the top row between the top bar and what is on the right.
        topRowLeft: topBar.x + topBar.width + 8
        topRowRight: Theme.compact ? (modelButtonPanel.visible ? modelButtonPanel.x : viewButtonPanel.x) - 8
                                   : historyPanel.visible ? historyPanel.x - 8 : window.width - Theme.insetRight
        // Regular windows: the tool palette ends above the hint (a short
        // window, e.g. a folding phone's inner display, stacks the hint over
        // the view buttons, where the palette would reach), leaving it two
        // lines. (Not from the hint's own height: the hint follows the
        // sketch, which follows the palette.)
        paletteMaxBottom: !Theme.compact && statusColumn.stacked ? viewPanel.y - 2 * Theme.margin - 40 : window.height
        topRowBottom: Math.max(topBar.y + topBar.height, Theme.compact && window.rightColumnY > Theme.insetTop
                                                         ? viewButtonPanel.y + viewButtonPanel.height : 0)
        keypad: keypad
        onFinished: viewport.forceActiveFocus()
        onMeasureRequested: (kind, dimensionId) => window.openMeasure(kind, { box: "dimension", id: dimensionId })
    }

    // ---------------------------------------------------------------- operation chip
    ValueChip {
        id: valueChip
        objectName: "valueChip"
        app: window.app
        // Nothing covers its field (the View menu may, while open: any choice
        // closes it; a message goes above it, or over it for a few seconds
        // when there is no room: see the toast).
        z: 6
        // The compact Model panel covers most of a phone: the chip waits until it closes.
        visible: window.app.operationActive && window.app.valueLabelVisible && !(Theme.compact && window.historyOpen)
        // A phone: a bar (its actions scroll sideways) beside the Model / View
        // buttons; held sideways, one row high, as wide as the room beside the
        // top bar when that is enough.
        // Only while the leading actions (Extrude's New body / Join / Cut)
        // fit beside the field: otherwise they go below it, in sight.
        singleRow: Theme.compact && window.width > window.height
                   && singleRowWidth - fieldWidth - 6 >= leadingActionsWidth
        readonly property real roomBesideTopBar: Math.floor(Math.min(viewButtonPanel.x, modelButtonPanel.visible ? modelButtonPanel.x : window.width)
                                                 - 8 - (topBar.x + topBar.width + 8)) - 1
        readonly property real singleRowWidth: roomBesideTopBar >= 380 ? roomBesideTopBar
                                             : Math.floor(Math.min(viewButtonPanel.x, axisTriad.x) - 8 - Theme.insetLeft) - 1
        // A regular window: its actions wrap to the room between the tool
        // palette and the Model panel, so it never needs to cover either
        // (the Duo's inner display with the panel open, where the wider chip
        // found no room and took the top bar's corner).
        readonly property real columnWidth: Math.floor((historyPanel.visible ? historyPanel.x : window.width - Theme.insetRight)
                                                       - (createPanel.visible ? createPanel.x + createPanel.width : Theme.insetLeft)
                                                       - 2 * window.chipPanelGap) - 1
        // Whole pixels, a pixel short: the layout rounds the chip's width up.
        maximumWidth: !Theme.compact ? Math.max(260, columnWidth)
                    : singleRow ? singleRowWidth
                    : Math.max(200, Math.floor(Math.min(viewButtonPanel.x, axisTriad.x) - 8 - Theme.insetLeft) - 1)
        // Where it goes (interact::placeValueChip): never over the selection,
        // the arrows or the point just tapped (app.keepClearRect), nor over
        // the controls. Phones: docked below the top bar or above the hint,
        // on the side farther from the selection and the arrow, and kept
        // there while the arrow is dragged. Larger windows: beside the arrow
        // tip (right, left, above, below), else in the free corner nearest to
        // it, else docked like on a phone. It keeps its spot while that stays
        // clear, so it moves along with the arrow instead of jumping. While
        // the value is typed on a touch screen, a phone's chip docks below the
        // top bar (the on-screen keyboard covers the bottom), and a larger
        // window's keeps off the keyboard (chipObstacles).
        readonly property var placement: visible ? window.app.placeValueChip({
            area: Qt.rect(Theme.insetLeft, Theme.insetTop, window.width - Theme.insetLeft - Theme.insetRight,
                          window.height - Theme.insetTop - Theme.insetBottom),
            avoid: window.chipObstacles(),
            size: Qt.size(width, height),
            tip: window.app.valueLabelPosition,
            fieldCenter: Theme.controlHeight / 2 + Theme.panelPadding,
            keepClear: window.app.keepClearRect,
            compact: Theme.compact,
            dockFirst: window.dockChipFirst,
            touch: Theme.touch,
            frozen: window.app.manipulatorDragging,
            typing: Theme.touch && valueChip.typing,
            excluded: valueChip.excludedSpot
        }) : null
        // A larger window: the spot that left the keypad no room clear of the
        // controls (placeKeypad), while that keypad is open: the chip and the
        // keypad are placed together.
        property string excludedSpot: ""
        x: placement ? placement.x : Theme.insetLeft
        y: placement ? placement.y : Theme.insetTop
        // The field toward the tip; a docked bar left-aligned, like the top bar.
        alignment: !placement || placement.spot === "above" || placement.spot === "below" ? Qt.AlignHCenter
                 : placement.spot === "left" ? Qt.AlignRight : Qt.AlignLeft
        keypad: keypad
        onFinished: viewport.forceActiveFocus()
        onMeasureRequested: (kind) => window.openMeasure(kind, { box: "value" })
        // A larger touch window with no clear spot for it: the view moves
        // instead (revealSelection). Where it docks first (the Duo's inner
        // display) the view stays as the user left it unless the chip found
        // no spot at all clear of the selection (a part filling the window).
        onPlacementChanged: if (Theme.touch && !Theme.compact && (!window.dockChipFirst || (placement && !placement.clear)))
                                Qt.callLater(window.revealSelection)
    }

    // ---------------------------------------------------------------- reference photo: Set scale
    ReferenceScaleOverlay {
        id: referenceScaleOverlay
        objectName: "referenceScaleOverlay"
        anchors.fill: parent
        app: window.app
        viewportItem: viewport
        keypad: keypad
        cardTop: topBar.y + topBar.height + 8
        // A phone: beside the view cube under the View button, not over it.
        cardRight: Theme.compact ? axisTriad.x - 8 : window.width - Theme.insetRight
    }

    // ---------------------------------------------------------------- numeric keypad
    // On a touch screen values are typed on the app's own keypad (the value
    // box, a sketch's live values and dimensions, the Model panel's numbers;
    // NumericKeypad.qml). A phone: docked along the bottom, the value chip at
    // the top, and the view moves so the selection stays in sight between
    // them. Larger windows: beside the value box, off the selection and the
    // controls (interact::placeKeypad); the value chip keeps off it (chipObstacles).
    NumericKeypad {
        id: keypad
        objectName: "numericKeypad"
        app: window.app
        z: 8 // over the value chip and the Model panel it types for
        // Along the whole bottom of a phone held upright (sideways it goes
        // to a bottom corner, at its own size: interact::placeKeypad).
        docked: Theme.compact && window.height >= window.width
        wide: Theme.compact && window.width > window.height
        shortKeys: docked && window.height - Theme.safeTop - Theme.safeBottom < 700
        width: docked ? window.width - Theme.safeLeft - Theme.safeRight - 8 : implicitWidth
        onClientChanged: {
            valueChip.excludedSpot = ""
            if (client)
                Qt.callLater(window.placeKeypad)
        }
        onHeightChanged: if (open) Qt.callLater(window.placeKeypad)
    }
    onWidthChanged: windowChanged()
    onHeightChanged: windowChanged()
    // The window changed size or safe area: the keypad goes where it fits
    // now, and the selection stays in sight. (The second only on touch: a
    // window changes size by turning, folding or Split View there, not by a
    // mouse dragging its edge step by step.)
    function windowChanged() {
        if (keypad.open)
            Qt.callLater(window.placeKeypad)
        if (Theme.touch)
            Qt.callLater(window.revealSelection)
    }
    // The safe area may change after the size (a folding phone's side bar
    // moves to the other side; iOS reports the new margins separately).
    Connections {
        target: Theme
        function onSafeTopChanged() { window.windowChanged() }
        function onSafeRightChanged() { window.windowChanged() }
        function onSafeBottomChanged() { window.windowChanged() }
        function onSafeLeftChanged() { window.windowChanged() }
    }

    // `afterReveal`: the view has just moved for the selection (revealSelection).
    function placeKeypad(afterReveal) {
        const client = keypad.client
        if (!client)
            return
        // (A phone held sideways: any bottom corner reaches the tool strip and
        // the hint above it, which are not needed while typing; the keypad
        // keeps off the buttons of the top row and down the right side.)
        const avoid = keypad.wide ? [topBar, viewPanel, axisTriad, modelButtonPanel, viewButtonPanel]
                                  : [topBar, createPanel, viewPanel, axisTriad, statusColumn, modelButtonPanel, viewButtonPanel]
        if (client.name !== "parameter" && client.name !== "measurement")
            avoid.push(historyPanel)
        if (client.name !== "valueChip")
            avoid.push(valueChip)
        const placement = app.placeKeypad({
            area: Qt.rect(Theme.safeLeft + 4, Theme.safeTop + 4, window.width - Theme.safeLeft - Theme.safeRight - 8,
                          window.height - Theme.safeTop - Theme.safeBottom - 8),
            size: Qt.size(keypad.width, keypad.height),
            target: client.target(),
            avoid: avoid.filter(item => item.visible).map(item => Qt.rect(item.x, item.y, item.width, item.height)),
            keepClear: client.keepClear === "selection" ? app.keepClearRect
                     : client.keepClear === "sketch" ? app.sketchScreenRect() : undefined,
            compact: Theme.compact
        })
        // (Not placed while it moves: the value chip must not flee from where
        // it is half-way, x moved and y not yet.)
        // A larger window where the keypad found no spot beside the value box
        // clear of the controls: the value box goes to its next spot (once
        // while the keypad is open; never the docked ones), then the keypad
        // is placed beside it again.
        const spot = valueChip.placement ? valueChip.placement.spot : ""
        if (!Theme.compact && !placement.clear && client.name === "valueChip" && valueChip.excludedSpot === ""
                && ["right", "left", "above", "below"].indexOf(spot) >= 0) {
            valueChip.excludedSpot = spot
            Qt.callLater(window.placeKeypad, afterReveal)
            return
        }
        keypad.placed = false
        keypad.x = placement.x
        keypad.y = placement.y
        keypad.placed = true
        if (client.avoidKeypad)
            client.avoidKeypad(Qt.rect(keypad.x, keypad.y, keypad.width, keypad.height))
        // A phone: the selection and its arrow move into sight in the room
        // the value chip (docked below the top bar while typing) and the
        // keypad leave: above the keypad, or beside it when the phone is
        // held sideways (revealKeepClear: only the arrow when the selection
        // is larger than that room).
        if (Theme.compact && client.keepClear === "selection" && valueChip.visible) {
            const top = valueChip.y + valueChip.height + 8
            const bottom = keypad.docked ? keypad.y - 8 : window.height - Theme.insetBottom
            const leftRoom = keypad.x - 8 - Theme.insetLeft
            const rightRoom = window.width - Theme.insetRight - (keypad.x + keypad.width + 8)
            const room = keypad.docked ? Qt.rect(Theme.insetLeft, top, window.width - Theme.insetLeft - Theme.insetRight, bottom - top)
                       : leftRoom >= rightRoom ? Qt.rect(Theme.insetLeft, top, leftRoom, bottom - top)
                       : Qt.rect(keypad.x + keypad.width + 8, top, rightRoom, bottom - top)
            // (Too little room: the view stays as it is.)
            if (room.width >= 120 && room.height >= 120)
                app.revealKeepClear(room)
        }
        if (client.keepClear === "selection" && !afterReveal)
            Qt.callLater(window.revealSelection)
    }

    // The selection and its arrow out of sight, or under the value box of a
    // larger touch window that is small for its controls, the value box and
    // a keypad (a folding phone's inner display, 951x669: no spot beside the
    // arrow is clear), e.g. after the window changed (folded, unfolded, a
    // Split View narrowed: the selection may be off screen). The view pans
    // them into the largest room the controls, the value box and the keypad
    // leave, all of the selection when it fits there, else its arrow
    // (revealKeepClear: never zooming out to fit a selection the view was
    // zoomed in on; the owner's Duo, build 68, zoomed back out at every
    // tap); the keypad then goes beside the value box again. Never while an
    // arrow is dragged. A phone's docked value box and keypad have their own
    // room (placeKeypad).
    function revealSelection() {
        if (!valueChip.visible || !valueChip.placement || app.manipulatorDragging)
            return
        // (Within the chip's margin of the selection, 20 px on touch, counts.)
        const keep = app.keepClearRect
        const m = 20
        const covered = keep && valueChip.x < keep.x + keep.width + m && keep.x - m < valueChip.x + valueChip.width
                        && valueChip.y < keep.y + keep.height + m && keep.y - m < valueChip.y + valueChip.height
        if (keep && (Theme.compact || !covered))
            return
        const area = Qt.rect(Theme.insetLeft, Theme.insetTop, window.width - Theme.insetLeft - Theme.insetRight,
                             window.height - Theme.insetTop - Theme.insetBottom)
        const avoid = window.chipObstacles().concat([Qt.rect(valueChip.x, valueChip.y, valueChip.width, valueChip.height)])
        if (keypad.visible && Theme.compact)
            avoid.push(Qt.rect(keypad.x, keypad.y, keypad.width, keypad.height))
        const room = app.largestFreeRect(area, avoid, m + 4)
        if (room.width >= 120 && room.height >= 120 && app.revealKeepClear(room) && keypad.open)
            Qt.callLater(window.placeKeypad, true)
    }

    // The controls the value chip must not cover, as window rectangles, and
    // the on-screen keyboard while it is up (in window coordinates; empty
    // where the platform does not say, and on a desktop).
    function chipObstacles() {
        const items = Theme.compact ? [topBar, modelButtonPanel, viewButtonPanel, axisTriad, statusColumn, createPanel]
                                    : [topBar, createPanel, historyPanel, viewPanel, axisTriad, statusColumn]
        const rects = items.filter(item => item.visible).map(item => Qt.rect(item.x, item.y, item.width, item.height))
        // The numeric keypad beside it (a larger window; a phone's is docked
        // along the bottom while the chip is at the top).
        if (keypad.visible && keypad.placed && !Theme.compact)
            rects.push(Qt.rect(keypad.x, keypad.y, keypad.width, keypad.height))
        if (Qt.inputMethod.visible)
            rects.push(Qt.inputMethod.keyboardRectangle)
        return rects
    }

    // ---------------------------------------------------------------- home
    // The start screen: at launch without a file, and File -> Home.
    HomeScreen {
        id: homeScreen
        objectName: "homeScreen"
        app: window.app
        anchors.fill: parent
        z: 90 // over the model and its panels; dialogs and the restore prompt go above
        onNewRequested: window.newProject()
        onOpenRequested: window.confirmDiscard(() => window.chooseFile(openDialog, (url) => window.app.openProject(url)))
        onImportRequested: window.importNewProject()
        onProjectRequested: (path) => window.confirmDiscard(() => window.app.openRecent(path))
        onSampleRequested: (name) => window.confirmDiscard(() => window.app.openSample(name))
        onMeasureRequested: measureScreen.open()
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // ---------------------------------------------------------------- measure
    // Measure (docs/MEASURE.md): the instruments, over the design and Home,
    // below Help, the dialogs and the toast.
    MeasureScreen {
        id: measureScreen
        objectName: "measureScreen"
        app: window.app
        anchors.fill: parent
        z: 95
        onUseValue: (text) => window.useMeasuredValue(text)
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // ---------------------------------------------------------------- help
    // Closing Help or About gives the keys back to Home when it is shown
    // (B or K must not edit the model hidden behind it).
    HelpOverlay {
        id: helpOverlay
        objectName: "helpOverlay"
        appFolder: window.app.savesToAppFolder
        share: window.app.canShare && window.app.savesToAppFolder
        anchors.fill: parent
        z: 100
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    AboutOverlay {
        id: aboutOverlay
        objectName: "aboutOverlay"
        app: window.app
        anchors.fill: parent
        z: 100
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
        sourceUrl: window.app.sourceCodeUrl
        buildText: window.app.buildDescription
        onLicensesRequested: licensesOverlay.open()
    }

    // About -> Licenses, over the About card (closing it returns there).
    LicensesOverlay {
        id: licensesOverlay
        objectName: "licensesOverlay"
        app: window.app
        anchors.fill: parent
        z: 101
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    PreferencesOverlay {
        id: preferencesOverlay
        objectName: "preferencesOverlay"
        app: window.app
        anchors.fill: parent
        z: 100
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // "Save changes?" before New, Open, Open Recent, Restore or closing.
    UnsavedOverlay {
        id: unsavedDialog
        objectName: "unsavedDialog"
        app: window.app
        anchors.fill: parent
        z: 120 // above the restore prompt, whose Restore asks it
        onSaveRequested: (action, cancelled) => {
            if (window.app.hasProjectPath()) {
                if (window.app.saveProject())
                    action()
                else if (cancelled)
                    cancelled()
            } else {
                window.afterSave = action
                window.afterSaveCancelled = cancelled
                window.saveAs()
            }
        }
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // iPhone Duo: Open... and Import STEP... explain the Files app's Share,
    // and Import STL... says it cannot be done there yet (chooseFile).
    // Above Home, where Open and Import STEP are.
    ShareFromFilesOverlay {
        id: shareFromFiles
        objectName: "shareFromFiles"
        app: window.app
        anchors.fill: parent
        z: 122
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // iPhone / iPad: Save asks for a name only (see saveAs()).
    SaveNameOverlay {
        id: saveNamePrompt
        objectName: "saveNamePrompt"
        app: window.app
        anchors.fill: parent
        z: 125 // above "Save changes?", whose Save may ask for the name
        onSaved: window.finishSaveAs(true)
        onCancelled: window.finishSaveAs(false)
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // The App Store purchase "Unlimited projects" (iPhone / iPad): above
    // every dialog, Save's name prompt included (its Save may open it).
    PurchaseOverlay {
        id: purchaseOverlay
        objectName: "purchaseOverlay"
        app: window.app
        anchors.fill: parent
        z: 128
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // A project opening in the background: above every dialog and Home,
    // below the toast (a project that cannot be opened says so there).
    LoadingOverlay {
        id: loadingOverlay
        objectName: "loadingOverlay"
        app: window.app
        anchors.fill: parent
        z: 129
        onActiveChanged: if (!active) window.focusViewUnlessPanel()
    }

    // After a crash: restore or discard the work that was not saved.
    RecoveryOverlay {
        id: recoveryOverlay
        objectName: "recoveryOverlay"
        app: window.app
        anchors.fill: parent
        z: 110
        onRestoreRequested: (session) => window.confirmDiscard(() => window.app.restoreRecovery(session))
        onVisibleChanged: if (!visible) window.focusViewUnlessPanel()
    }

    // ---------------------------------------------------------------- toast
    // Above everything, Home and the dialogs included: a message about what
    // was just started there (a file that cannot be opened) must be seen.
    // It takes no input, so nothing underneath stops working. In a narrow
    // window (a phone) a long message wraps instead of running off screen.
    Rectangle {
        id: toast
        objectName: "toast"
        property alias text: toastText.text
        // Where it rests: above the hint and the tool strip in a compact window.
        readonly property real restBottom: Theme.compact ? statusColumn.y - 8 : window.height - 72 - Theme.safeBottom
        // The value chip may sit there too (docked above the hint, or its
        // arrow tip low on the screen): then the message goes above the chip if there is room below the top
        // bar, and is drawn over it otherwise (z), for the few seconds it shows.
        readonly property bool chipInTheWay: valueChip.visible && valueChip.y < restBottom
            && valueChip.y + valueChip.height > restBottom - height
            && valueChip.x < x + width && valueChip.x + valueChip.width > x
        readonly property bool roomAboveChip: valueChip.y - 8 - height >= topBar.y + topBar.height + 8
        z: 130 // above everything, Home and the dialogs included (it takes no input), so no message goes unseen
        anchors { horizontalCenter: parent.horizontalCenter; bottom: parent.bottom
                  bottomMargin: window.height - (chipInTheWay && roomAboveChip ? valueChip.y - 8 : restBottom) }
        width: toastText.width + 32
        height: Math.max(38, toastText.implicitHeight + 16)
        radius: Math.min(19, height / 2)
        color: Theme.toast
        opacity: 0
        visible: opacity > 0
        Text {
            id: toastText
            objectName: "toastText"
            anchors.centerIn: parent
            width: Math.min(implicitWidth, window.width - Theme.insetLeft - Theme.insetRight - 32)
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            textFormat: Text.PlainText // names from files are shown as they are
            color: "white"
            font.pixelSize: 13
        }
        Behavior on opacity { NumberAnimation { duration: 180 } }
        Timer { id: toastTimer; interval: 3200; onTriggered: toast.opacity = 0 }
        function show(message) {
            text = message
            opacity = 0.94
            // Long messages (what an import skipped) stay longer.
            toastTimer.interval = Math.min(8000, 3200 + Math.max(0, message.length - 50) * 45)
            toastTimer.restart()
        }
    }

    Connections {
        target: window.app
        function onMessage(text) { toast.show(text) }
        // A file from another app ("Open in OpenShape") while there are
        // unsaved changes: asked about first, as Home's Open does.
        function onIncomingFileWaiting() {
            window.confirmDiscard(() => window.app.openPendingIncomingFile(), () => window.app.dropPendingIncomingFile())
        }
        // Unlimited projects were unlocked: what waited for it goes ahead.
        function onProjectAllowed(action, argument) {
            if (action === "new")
                window.newProject()
            else if (action === "import")
                window.importNewProject()
            else if (action === "save") {
                if (saveNamePrompt.visible)
                    saveNamePrompt.save()
                else
                    window.app.saveInAppFolder(argument)
            }
        }
    }

    // ---------------------------------------------------------------- safe-area preview
    // With --safe-area: shade what a phone's Dynamic Island, rounded corners
    // and home indicator take, so screenshots show that nothing sits there.
    Item {
        anchors.fill: parent
        z: 1000
        visible: window.simulatingSafeArea && window.shadeSafeArea
        enabled: false
        Rectangle { anchors { left: parent.left; right: parent.right; top: parent.top } height: Theme.safeTop; color: "#33D93F42" }
        Rectangle { anchors { left: parent.left; right: parent.right; bottom: parent.bottom } height: Theme.safeBottom; color: "#33D93F42" }
        Rectangle { anchors { left: parent.left; top: parent.top; bottom: parent.bottom } width: Theme.safeLeft; color: "#33D93F42" }
        Rectangle { anchors { right: parent.right; top: parent.top; bottom: parent.bottom } width: Theme.safeRight; color: "#33D93F42" }
        // The island: top center in portrait, on the left side in landscape.
        Rectangle {
            readonly property bool portrait: window.height >= window.width
            visible: portrait ? Theme.safeTop > 40 : Theme.safeLeft > 40
            width: portrait ? 126 : 37
            height: portrait ? 37 : 126
            radius: 18.5
            color: "black"
            x: portrait ? (parent.width - width) / 2 : 11
            y: portrait ? 11 : (parent.height - height) / 2
        }
        Rectangle { // the home indicator
            visible: Theme.safeBottom > 0
            width: Math.min(140, parent.width / 3)
            height: 5
            radius: 2.5
            color: "black"
            x: (parent.width - width) / 2
            y: parent.height - 8 - height
        }
    }

    // ---------------------------------------------------------------- dialogs
    // On iOS Open is the system document picker (Qt's FileDialog), starting
    // in OpenShape's folder; saving and exporting need no dialog there.
    FileDialog {
        id: openDialog
        title: "Open project"
        currentFolder: window.app.projectFolder !== "" ? window.app.projectFolder : window.app.appFolderUrl
        nameFilters: ["FoldForm projects (*.openshape)"]
        onAccepted: window.app.openProject(selectedFile)
    }
    FileDialog {
        id: saveDialog
        title: "Save project"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "openshape"
        currentFolder: window.app.projectFolder
        nameFilters: ["FoldForm projects (*.openshape)"]
        onAccepted: window.finishSaveAs(window.app.saveProjectAs(selectedFile))
        onRejected: window.finishSaveAs(false)
    }
    FileDialog {
        id: importDialog
        title: "Import STEP"
        nameFilters: ["STEP files (*.step *.stp *.STEP *.STP)"]
        onAccepted: window.acceptImport(selectedFile)
    }
    FileDialog {
        id: referencePhotoDialog
        title: "Add Reference Photo"
        nameFilters: ["Pictures (*.jpg *.jpeg *.png *.JPG *.JPEG *.PNG *.webp *.bmp *.tif *.tiff)"]
        onAccepted: window.app.addReferenceImage(selectedFile.toString(), 0, "XY")
    }
    FileDialog {
        id: importStlDialog
        title: "Import STL"
        nameFilters: ["STL meshes (*.stl *.STL)"]
        onAccepted: window.app.importStl(selectedFile)
    }
    FileDialog {
        id: stepDialog
        title: "Export STEP"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "step"
        nameFilters: ["STEP files (*.step *.stp)"]
        onAccepted: window.app.exportStep(selectedFile)
    }
    FileDialog {
        id: stlDialog
        title: "Export STL"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "stl"
        nameFilters: ["STL files (*.stl)"]
        onAccepted: window.app.exportStl(selectedFile)
    }
    FileDialog {
        id: threeMfDialog
        title: "Export 3MF"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "3mf"
        nameFilters: ["3MF files (*.3mf)"]
        onAccepted: window.app.export3mf(selectedFile)
    }
}
