// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// An entry of a DarkMenu.
MenuItem {
    id: control

    implicitHeight: 40

    contentItem: Label {
        leftPadding: 8
        text: control.text
        color: control.enabled ? Theme.text : Theme.muted
        verticalAlignment: Text.AlignVCenter
    }
    background: Rectangle {
        radius: 2
        color: control.highlighted ? Theme.selected : "transparent"
    }
}
