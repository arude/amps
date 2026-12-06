// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The right half: the playlist. Double-click or Enter plays an entry.
Rectangle {
    id: root

    required property PlaylistModel playlistModel
    required property Player player
    readonly property Addon itemAddon: Addons.provider("playlist_item", Addons.playlistItems)

    color: Theme.panel
    radius: Theme.radius

    function play(row: int) {
        root.playlistModel.current_index = row;
        root.player.playing = true;
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.topMargin: Theme.padding
        anchors.leftMargin: Theme.gap
        anchors.rightMargin: Theme.gap
        spacing: 2

        Label {
            text: qsTr("Playlist")
            color: Theme.text
            font.pixelSize: Theme.fontHeading
            font.bold: true
            Layout.leftMargin: Theme.gap
            Layout.topMargin: 4
        }
        Label {
            text: (root.playlistModel.count === 1 ? qsTr("1 entry") : qsTr("%1 entries").arg(Format.count(root.playlistModel.count))) + " • " + Format.longDuration(root.playlistModel.total_duration)
            color: Theme.subdued
            font.pixelSize: Theme.fontSmall
            Layout.leftMargin: Theme.gap
            Layout.bottomMargin: Theme.gap
        }

        ListView {
            id: entries

            clip: true
            model: root.playlistModel
            currentIndex: -1
            boundsBehavior: Flickable.StopAtBounds
            keyNavigationEnabled: true
            highlightMoveDuration: 0
            Layout.fillWidth: true
            Layout.fillHeight: true

            ScrollBar.vertical: ThinScrollBar {}

            Keys.onReturnPressed: root.play(currentIndex)
            Keys.onEnterPressed: root.play(currentIndex)

            delegate: ItemRow {
                width: ListView.view.width
                addon: root.itemAddon
                point: "playlist_item"
                current: index === root.playlistModel.current_index
                playing: current && root.player.playing
                selected: ListView.isCurrentItem
                onClicked: {
                    entries.currentIndex = index;
                    entries.forceActiveFocus();
                }
                onActivated: root.play(index)
            }

            footer: Item {
                width: ListView.view.width
                height: Theme.padding
            }

            Connections {
                target: root.playlistModel

                function onCurrent_changed() {
                    if (root.playlistModel.current_index >= 0)
                        entries.positionViewAtIndex(root.playlistModel.current_index, ListView.Contain);
                }
            }

            Label {
                anchors.centerIn: parent
                visible: entries.count === 0
                color: Theme.subdued
                font.pixelSize: Theme.fontTitle
                text: qsTr("The playlist is empty. Double-click a search result to add it.")
            }
        }
    }
}
