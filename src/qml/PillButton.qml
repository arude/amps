// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// A rounded text button: white for the main action, outlined otherwise.
Button {
    id: control

    property bool primary

    implicitHeight: 40
    leftPadding: 28
    rightPadding: 28
    font.bold: true
    scale: hovered && !down ? 1.04 : 1

    contentItem: Label {
        text: control.text
        font: control.font
        color: control.primary ? "black" : Theme.text
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
    background: Rectangle {
        radius: height / 2
        color: control.primary ? (control.down ? Theme.subdued : Theme.text) : "transparent"
        border.width: control.primary ? 0 : 1
        border.color: control.hovered ? Theme.text : Theme.muted
    }
}
