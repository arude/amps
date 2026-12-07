// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The second window, meant for a second screen: the video while a video
// plays, otherwise what is playing and the next few entries.
Window {
    id: root

    required property PlaylistModel playlist_model
    required property Player player

    readonly property var current: playlist_model.current
    readonly property bool has_video: current.kind === "video"
    // Sizes follow the window, so it reads from across the room on a TV.
    readonly property real zoom: Math.max(0.6, Math.min(height / 540, 2.5))

    width: 960
    height: 540
    minimumWidth: 480
    minimumHeight: 270
    color: "black"
    title: qsTr("amps – Now playing")

    VideoSurface {
        anchors.fill: parent
        visible: root.has_video
        title: root.current.title ?? ""
        artist: root.current.artist ?? ""
    }

    // Now playing, for audio.
    Rectangle {
        anchors.fill: parent
        visible: !root.has_video
        gradient: Gradient {
            GradientStop { position: 0; color: Theme.art_dark(root.current.art_hue ?? 0) }
            GradientStop { position: 1; color: "black" }
        }

        Label {
            anchors.centerIn: parent
            visible: root.current.title === undefined
            text: qsTr("Nothing is playing.")
            color: Theme.subdued
            font.pixelSize: 20 * root.zoom
        }

        RowLayout {
            visible: root.current.title !== undefined
            anchors.fill: parent
            anchors.margins: 48 * root.zoom
            spacing: 40 * root.zoom

            ArtTile {
                size: Math.min(root.height * 0.55, root.width * 0.3)
                hue: root.current.art_hue ?? 0
                kind: root.current.kind ?? "audio"
                Layout.alignment: Qt.AlignVCenter
            }

            ColumnLayout {
                spacing: 6 * root.zoom
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignVCenter

                Label {
                    text: qsTr("NOW PLAYING")
                    color: Theme.accent
                    font.pixelSize: 13 * root.zoom
                    font.bold: true
                    font.letterSpacing: 1.5
                }
                Label {
                    text: root.current.title ?? ""
                    color: Theme.text
                    font.pixelSize: 44 * root.zoom
                    font.bold: true
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
                Label {
                    text: root.current.artist ?? ""
                    color: Theme.subdued
                    font.pixelSize: 22 * root.zoom
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Label {
                    visible: root.playlist_model.upcoming.length > 0
                    text: qsTr("UP NEXT")
                    color: Theme.subdued
                    font.pixelSize: 12 * root.zoom
                    font.bold: true
                    font.letterSpacing: 1.5
                    Layout.topMargin: 28 * root.zoom
                }

                // Each one smaller and fainter than the one before.
                Repeater {
                    model: root.playlist_model.upcoming

                    Label {
                        required property var modelData
                        required property int index

                        text: modelData.title + "  ·  " + modelData.artist
                        color: Theme.text
                        opacity: 0.85 - index * 0.2
                        font.pixelSize: (20 - index * 2.5) * root.zoom
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                }
            }
        }

        // Progress along the bottom edge.
        Rectangle {
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            height: 3
            width: root.player.duration > 0 ? parent.width * root.player.position / root.player.duration : 0
            color: Theme.accent
        }
    }
}
