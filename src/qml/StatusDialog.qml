// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The status dialog. Empty until there is status to show.
ThemedDialog {
    id: root

    title: qsTr("Status")
    width: 520
    height: 360

    footer: Item {
        implicitHeight: 72

        PillButton {
            anchors.centerIn: parent
            primary: true
            text: qsTr("Close")
            onClicked: root.close()
        }
    }
}
