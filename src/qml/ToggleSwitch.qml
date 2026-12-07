// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// An on/off switch, green when on.
Switch {
    id: control

    leftPadding: 0
    rightPadding: 0

    indicator: Rectangle {
        x: control.width - width - control.rightPadding
        y: (control.height - height) / 2
        implicitWidth: 40
        implicitHeight: 22
        radius: height / 2
        color: control.checked ? Theme.accent : Theme.track
        opacity: control.enabled ? 1 : 0.4

        Rectangle {
            x: control.checked ? parent.width - width - 3 : 3
            anchors.verticalCenter: parent.verticalCenter
            width: 16
            height: 16
            radius: 8
            color: control.checked ? "black" : Theme.text

            Behavior on x {
                NumberAnimation { duration: 120 }
            }
        }
    }
    contentItem: Label {
        rightPadding: control.indicator.width + control.spacing
        text: control.text
        color: Theme.text
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WordWrap
    }
}
