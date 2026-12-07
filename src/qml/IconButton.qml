// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// A round, flat button showing one icon from icons/. An active one is green,
// with a dot underneath, as Spotify marks shuffle and repeat.
Button {
    id: control

    property string icon_name
    property int icon_size: 20
    property string tip
    // A switch that is on. Bound rather than checked, which a click would
    // toggle on its own, breaking the binding.
    property bool active
    property color icon_color: active ? Theme.accent : hovered ? Theme.text : Theme.subdued

    display: AbstractButton.IconOnly
    flat: true
    padding: 6
    focusPolicy: Qt.NoFocus
    icon.source: Theme.icon(icon_name)
    icon.width: icon_size
    icon.height: icon_size
    icon.color: enabled ? icon_color : Theme.muted

    ToolTip.visible: hovered && tip.length > 0
    ToolTip.delay: 600
    ToolTip.text: tip

    background: Rectangle {
        implicitWidth: 32
        implicitHeight: 32
        radius: height / 2
        color: control.down ? Theme.selected : control.hovered ? Theme.hover : "transparent"

        Rectangle {
            visible: control.active
            width: 4
            height: 4
            radius: 2
            color: Theme.accent
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: -2
        }
    }
}
