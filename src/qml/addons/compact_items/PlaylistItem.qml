// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Amps

// A playlist row on one line: number or bars, title, artist and duration.
AddonItem {
    id: root

    readonly property bool show_kind: addon?.setting("show_kind") ?? true
    readonly property bool show_duration: addon?.setting("show_duration") ?? true

    implicitHeight: 32

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 16
        spacing: 10

        Item {
            Layout.preferredWidth: 22
            implicitHeight: 16

            Label {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: !root.current
                text: root.row + 1
                color: Theme.subdued
                font.pixelSize: Theme.font_small
            }
            PlayingBars {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: root.current
                running: root.playing
                implicitHeight: 12
            }
        }
        Icon {
            visible: root.show_kind
            icon_name: root.entry?.kind ?? "audio"
            size: 16
            color: Theme.subdued
        }
        Label {
            text: root.entry?.title ?? ""
            color: root.current ? Theme.accent : Theme.text
            elide: Text.ElideRight
            // As wide as it needs; it gives way to the artist only when both
            // do not fit.
            Layout.preferredWidth: implicitWidth
            Layout.minimumWidth: 60
        }
        Label {
            text: "· " + (root.entry?.artist ?? "")
            color: Theme.subdued
            elide: Text.ElideRight
            Layout.fillWidth: true
        }
        Label {
            visible: root.show_duration
            text: Format.duration(root.entry?.duration ?? 0)
            color: Theme.subdued
        }
    }
}
