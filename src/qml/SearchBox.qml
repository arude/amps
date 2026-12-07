// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// The pill-shaped search box, with a clear button once there is text.
TextField {
    id: control

    implicitHeight: 44
    leftPadding: 44
    rightPadding: 40
    color: Theme.text
    selectionColor: Theme.accent
    selectedTextColor: "black"
    placeholderText: qsTr("What do you want to play?")
    placeholderTextColor: Theme.subdued
    font.pixelSize: Theme.font_title

    Keys.onEscapePressed: clear()

    background: Rectangle {
        radius: height / 2
        color: control.hovered || control.activeFocus ? Theme.hover : Theme.field
        border.width: control.activeFocus ? 2 : control.hovered ? 1 : 0
        border.color: control.activeFocus ? Theme.text : Theme.selected
    }

    Icon {
        anchors.left: parent.left
        anchors.leftMargin: 14
        anchors.verticalCenter: parent.verticalCenter
        icon_name: "search"
        size: 20
        color: control.activeFocus ? Theme.text : Theme.subdued
    }

    IconButton {
        anchors.right: parent.right
        anchors.rightMargin: 6
        anchors.verticalCenter: parent.verticalCenter
        visible: control.text.length > 0
        icon_name: "clear"
        icon_size: 16
        tip: qsTr("Clear")
        onClicked: {
            control.clear();
            control.forceActiveFocus();
        }
    }
}
