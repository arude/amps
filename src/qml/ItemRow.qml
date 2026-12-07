// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick

// A list row whose content an addon builds. The row itself provides the
// hover and selection highlight and the clicks, the same for every addon.
Rectangle {
    id: root

    required property int index
    required property var model
    property alias addon: slot.addon
    property alias point: slot.point
    property bool current
    property bool playing
    property bool selected

    signal clicked
    signal activated

    implicitHeight: Math.max(slot.implicitHeight, 32)
    radius: 4
    color: selected ? Theme.selected : mouse.containsMouse ? Theme.hover : "transparent"

    // Underneath the content, so that an addon's own controls, if it has any,
    // still take their clicks; plain content lets them through to here.
    MouseArea {
        id: mouse

        anchors.fill: parent
        hoverEnabled: true
        onClicked: root.clicked()
        onDoubleClicked: root.activated()
    }

    AddonSlot {
        id: slot

        anchors.fill: parent
        entry: root.model
        row: root.index
        current: root.current
        playing: root.playing
        hovered: mouse.containsMouse
    }
}
