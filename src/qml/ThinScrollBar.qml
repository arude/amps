// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// A scroll bar that keeps out of the way until the list is hovered or scrolled.
ScrollBar {
    id: control

    policy: ScrollBar.AsNeeded
    minimumSize: 0.04

    contentItem: Rectangle {
        implicitWidth: 8
        radius: 4
        color: control.pressed ? "#a0ffffff" : "#60ffffff"
        opacity: control.active ? 1 : 0

        Behavior on opacity {
            NumberAnimation { duration: 200 }
        }
    }
}
