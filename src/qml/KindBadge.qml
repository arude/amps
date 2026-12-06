// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// A small grey tag naming a kind, as Spotify tags explicit tracks with an E.
// Shows nothing for audio, the common case.
Rectangle {
    id: root

    property string kind

    visible: kind === "video" || kind === "playlist"
    implicitWidth: label.implicitWidth + 8
    implicitHeight: 16
    radius: 2
    color: Theme.subdued

    Label {
        id: label

        anchors.centerIn: parent
        text: root.kind === "video" ? qsTr("VIDEO") : qsTr("PLAYLIST")
        color: Theme.panel
        font.pixelSize: 9
        font.bold: true
    }
}
