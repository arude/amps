// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// The main window: search on the left, the playlist on the right, the player
// bar along the bottom. The video window opens beside it.
ApplicationWindow {
    id: window

    required property SearchModel searchModel
    required property PlaylistModel playlistModel
    required property Player player

    width: 1280
    height: 800
    minimumWidth: 860
    minimumHeight: 520
    visible: true
    title: qsTr("amps")
    color: Theme.window
    font.pixelSize: Theme.fontBody

    // Colours for the stock controls that are not restyled, such as ToolTip
    // and the text fields, and for the dialogs, which inherit them.
    palette {
        window: Theme.popup
        windowText: Theme.text
        base: Theme.field
        alternateBase: Theme.hover
        text: Theme.text
        button: Theme.hover
        buttonText: Theme.text
        highlight: Theme.accent
        highlightedText: "black"
        placeholderText: Theme.subdued
        mid: Theme.selected
        midlight: Theme.track
        dark: Theme.elevated
        light: Theme.track
        toolTipBase: Theme.popup
        toolTipText: Theme.text
    }

    // Quit rather than leave the video window open on its own.
    onClosing: Qt.quit()

    Item {
        id: panes

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: playerBar.top
        anchors.margins: Theme.gap
        anchors.bottomMargin: 0

        // Split evenly; not resizable for now.
        SearchPane {
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: (panes.width - Theme.gap) / 2
            searchModel: window.searchModel
            playlistModel: window.playlistModel
            onStatusRequested: statusDialog.open()
            onOptionsRequested: optionsDialog.open()
            onQuitRequested: Qt.quit()
            onQueued: title => toast.show(qsTr("Added “%1” to the playlist").arg(title))
        }

        PlaylistPane {
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: (panes.width - Theme.gap) / 2
            playlistModel: window.playlistModel
            player: window.player
        }

        Toast {
            id: toast

            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 24
        }
    }

    PlayerBar {
        id: playerBar

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        playlistModel: window.playlistModel
        player: window.player
        videoWindowShown: videoWindow.visible
        onVideoWindowToggled: videoWindow.visible = !videoWindow.visible
    }

    VideoWindow {
        id: videoWindow

        // A window of its own rather than one kept above the main window, so
        // it can go full screen on another display.
        transientParent: null
        visible: true
        playlistModel: window.playlistModel
        player: window.player

        // Beside the main window to start with. Set once rather than bound,
        // so it stays where the user puts it when the main window moves.
        Component.onCompleted: {
            x = window.x + window.width + 2 * Theme.gap;
            y = window.y;
        }
    }

    OptionsDialog {
        id: optionsDialog
    }

    StatusDialog {
        id: statusDialog
    }
}
