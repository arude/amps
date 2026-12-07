// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// The white, round play and pause button in the middle of the player bar.
AbstractButton {
    id: control

    property bool playing

    implicitWidth: 36
    implicitHeight: 36
    focusPolicy: Qt.NoFocus
    scale: down ? 0.96 : hovered ? 1.06 : 1

    Behavior on scale {
        NumberAnimation { duration: 80 }
    }

    background: Rectangle {
        radius: width / 2
        color: Theme.text
    }

    contentItem: Item {
        Icon {
            anchors.centerIn: parent
            icon_name: control.playing ? "pause" : "play"
            size: 18
            color: "black"
        }
    }
}
