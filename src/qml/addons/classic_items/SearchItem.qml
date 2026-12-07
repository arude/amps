// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Amps

// A search result as a library row: number, cover art, title over artist,
// album, date added and duration. The columns match SearchHeader.qml.
AddonItem {
    id: root

    readonly property bool show_art: addon?.setting("show_art") ?? true
    readonly property bool show_album: (addon?.setting("show_album") ?? true) && width > 560
    readonly property bool show_date: width > 420
    readonly property string date_style: addon?.setting("date_style") ?? "short"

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
                visible: !root.hovered
                text: root.row + 1
                color: Theme.subdued
                font.pixelSize: Theme.font_title
            }
            Icon {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: root.hovered
                icon_name: "play"
                size: 16
            }
        }

        RowLayout {
            spacing: 12
            Layout.fillWidth: true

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
                    color: Theme.text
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
                        font.pixelSize: Theme.font_body
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                }
            }
        }

        Label {
            visible: root.show_album
            text: root.entry?.album ?? ""
            color: Theme.subdued
            elide: Text.ElideRight
            Layout.preferredWidth: Math.round(root.width * 0.24)
        }
        Label {
            visible: root.show_date
            text: root.entry?.date_added ? Format.date(root.entry?.date_added, root.date_style) : ""
            color: Theme.subdued
            elide: Text.ElideRight
            Layout.preferredWidth: 104
        }
        Label {
            text: Format.duration(root.entry?.duration ?? 0)
            color: Theme.subdued
            horizontalAlignment: Text.AlignRight
            Layout.preferredWidth: 48
        }
    }
}
