// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// Where libmpv will draw the video. A placeholder until the player is hooked
// up: the real one renders through mpv's render API into this item.
Rectangle {
    id: root

    property string title
    property string artist

    color: "black"

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 12

        Icon {
            icon_name: "video"
            size: 64
            color: "#333333"
            Layout.alignment: Qt.AlignHCenter
        }
        Label {
            text: qsTr("libmpv video output")
            color: "#555555"
            font.pixelSize: Theme.font_title
            Layout.alignment: Qt.AlignHCenter
        }
    }

    // Caption along the bottom, over a fade.
    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 96
        gradient: Gradient {
            GradientStop { position: 0; color: "transparent" }
            GradientStop { position: 1; color: "#cc000000" }
        }

        ColumnLayout {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.margins: 20
            spacing: 2

            Label {
                text: root.title
                color: Theme.text
                font.pixelSize: 20
                font.bold: true
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            Label {
                text: root.artist
                color: Theme.subdued
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
        }
    }
}
