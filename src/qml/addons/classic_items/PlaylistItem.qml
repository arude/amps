// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Amps

// A playlist row: number, or bars while playing, cover art, title over artist
// and duration. The current entry's title is green.
AddonItem {
    id: root

    readonly property bool show_art: addon?.setting("show_art") ?? true

    implicitHeight: 56

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        spacing: 16

        Item {
            Layout.preferredWidth: 24
            implicitHeight: 20

            Label {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: !root.hovered && !root.current
                text: root.row + 1
                color: Theme.subdued
                font.pixelSize: Theme.font_title
            }
            PlayingBars {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: root.current && !root.hovered
                running: root.playing
            }
            Icon {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: root.hovered
                icon_name: root.current && root.playing ? "pause" : "play"
                size: 16
            }
        }

        ArtTile {
            visible: root.show_art
            size: 40
            hue: root.entry?.art_hue ?? 0
            kind: root.entry?.kind ?? "audio"
        }

        ColumnLayout {
            spacing: 2
            Layout.fillWidth: true

            Label {
                text: root.entry?.title ?? ""
                color: root.current ? Theme.accent : Theme.text
                font.pixelSize: Theme.font_title
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            RowLayout {
                spacing: 6
                Layout.fillWidth: true

                KindBadge {
                    kind: root.entry?.kind ?? ""
                }
                Label {
                    text: root.entry?.artist ?? ""
                    color: Theme.subdued
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }
        }

        Label {
            text: Format.duration(root.entry?.duration ?? 0)
            color: Theme.subdued
            horizontalAlignment: Text.AlignRight
            Layout.preferredWidth: 48
        }
    }
}
