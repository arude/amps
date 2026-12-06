// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The strip along the bottom: what is playing on the left, the transport
// controls and progress in the middle, the video window and volume on the right.
Rectangle {
    id: root

    required property PlaylistModel playlistModel
    required property Player player
    property bool videoWindowShown

    signal videoWindowToggled

    readonly property var current: playlistModel.current

    color: Theme.window
    implicitHeight: 88

    // Now playing.
    RowLayout {
        anchors.left: parent.left
        anchors.leftMargin: Theme.padding
        anchors.verticalCenter: parent.verticalCenter
        width: parent.width * 0.28
        spacing: 12
        visible: root.current.title !== undefined

        ArtTile {
            size: 56
            hue: root.current.art_hue ?? 0
            kind: root.current.kind ?? "audio"
        }
        ColumnLayout {
            spacing: 2
            Layout.fillWidth: true

            Label {
                text: root.current.title ?? ""
                color: Theme.text
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            Label {
                text: root.current.artist ?? ""
                color: Theme.subdued
                font.pixelSize: Theme.fontSmall
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
        }
    }

    // Transport and progress.
    ColumnLayout {
        anchors.centerIn: parent
        width: Math.min(parent.width * 0.4, 720)
        spacing: 4

        RowLayout {
            spacing: 12
            Layout.alignment: Qt.AlignHCenter

            IconButton {
                iconName: "shuffle"
                tip: qsTr("Shuffle")
                active: root.player.shuffle
                onClicked: root.player.shuffle = !root.player.shuffle
            }
            IconButton {
                iconName: "previous"
                tip: qsTr("Previous")
                onClicked: root.player.previous()
            }
            PlayButton {
                playing: root.player.playing
                ToolTip.visible: hovered
                ToolTip.delay: 600
                ToolTip.text: playing ? qsTr("Pause") : qsTr("Play")
                onClicked: root.player.toggle_playing()
            }
            IconButton {
                iconName: "next"
                tip: qsTr("Next")
                onClicked: root.player.next()
            }
            IconButton {
                iconName: "repeat"
                tip: qsTr("Repeat")
                active: root.player.repeat
                onClicked: root.player.repeat = !root.player.repeat
            }
        }

        RowLayout {
            spacing: 8
            Layout.fillWidth: true

            Label {
                text: Format.duration(progress.pressed ? progress.value : root.player.position)
                color: Theme.subdued
                font.pixelSize: Theme.fontSmall
                horizontalAlignment: Text.AlignRight
                Layout.preferredWidth: 40
            }
            ProgressSlider {
                id: progress

                from: 0
                to: Math.max(1, root.player.duration)
                enabled: root.player.duration > 0
                Layout.fillWidth: true
                onMoved: root.player.position = Math.round(value)

                // Moving the slider replaces a plain binding on value; this
                // one comes back once it is let go.
                Binding on value {
                    value: root.player.position
                    when: !progress.pressed
                }
            }
            Label {
                text: Format.duration(root.player.duration)
                color: Theme.subdued
                font.pixelSize: Theme.fontSmall
                Layout.preferredWidth: 40
            }
        }
    }

    // Video window and volume.
    RowLayout {
        anchors.right: parent.right
        anchors.rightMargin: Theme.padding
        anchors.verticalCenter: parent.verticalCenter
        spacing: 4

        IconButton {
            iconName: "screen"
            tip: root.videoWindowShown ? qsTr("Hide the video window") : qsTr("Show the video window")
            active: root.videoWindowShown
            onClicked: root.videoWindowToggled()
        }
        IconButton {
            iconName: root.player.muted || root.player.volume === 0 ? "volume-mute" : "volume"
            tip: root.player.muted ? qsTr("Unmute") : qsTr("Mute")
            onClicked: root.player.muted = !root.player.muted
        }
        ProgressSlider {
            id: volume

            from: 0
            to: 100
            Layout.preferredWidth: 100
            onMoved: {
                root.player.volume = Math.round(value);
                root.player.muted = false;
            }

            Binding on value {
                value: root.player.muted ? 0 : root.player.volume
                when: !volume.pressed
            }
        }
    }
}
