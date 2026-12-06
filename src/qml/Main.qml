// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls

ApplicationWindow {
    id: window

    // Handed over by amps_gui; the window does not use them yet.
    required property SearchModel searchModel
    required property PlaylistModel playlistModel
    required property Player player

    width: 640
    height: 480
    visible: true
    title: qsTr("amps")

    Button {
        anchors.centerIn: parent
        text: qsTr("Close")
        onClicked: window.close()
    }
}
