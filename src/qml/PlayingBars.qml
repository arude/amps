// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick

// The animated bars that mark the entry playing; they stand still when paused.
Item {
    id: root

    property bool running

    implicitWidth: 14
    implicitHeight: 14

    Row {
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 2

        Repeater {
            model: [0.55, 1.0, 0.75]

            Rectangle {
                id: bar

                required property real modelData
                required property int index

                anchors.bottom: parent.bottom
                width: 3
                height: root.height * modelData
                color: Theme.accent

                SequentialAnimation on height {
                    running: root.running
                    loops: Animation.Infinite
                    alwaysRunToEnd: true

                    NumberAnimation {
                        to: root.height * 0.25
                        duration: 260 + bar.index * 90
                        easing.type: Easing.InOutQuad
                    }
                    NumberAnimation {
                        to: root.height * bar.modelData
                        duration: 260 + bar.index * 90
                        easing.type: Easing.InOutQuad
                    }
                }
            }
        }
    }
}
