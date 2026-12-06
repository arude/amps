// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// A short message that shows near the bottom of the window and fades again.
Rectangle {
    id: root

    function show(message: string) {
        label.text = message;
        fade.restart();
    }

    implicitWidth: label.implicitWidth + 32
    implicitHeight: 36
    radius: 4
    color: "#3d91f4"
    opacity: 0
    visible: opacity > 0

    Label {
        id: label

        anchors.centerIn: parent
        color: Theme.text
        font.bold: true
    }

    SequentialAnimation {
        id: fade

        NumberAnimation { target: root; property: "opacity"; to: 1; duration: 120 }
        PauseAnimation { duration: 1800 }
        NumberAnimation { target: root; property: "opacity"; to: 0; duration: 300 }
    }
}
