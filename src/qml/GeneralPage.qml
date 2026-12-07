// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// A placeholder page, to show where general options go. Nothing on it does
// anything yet.
ColumnLayout {
    spacing: 16

    Label {
        text: qsTr("A placeholder: none of these options do anything yet.")
        color: Theme.subdued
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
    }

    RowLayout {
        spacing: 16
        Layout.fillWidth: true

        Label {
            text: qsTr("Language")
            color: Theme.text
            Layout.fillWidth: true
        }
        DarkComboBox {
            model: [qsTr("System default"), "English", "Deutsch"]
            Layout.preferredWidth: 200
        }
    }

    ToggleSwitch {
        text: qsTr("Open the video window on start")
        checked: true
        Layout.fillWidth: true
    }
    ToggleSwitch {
        text: qsTr("Restore the playlist on start")
        checked: true
        Layout.fillWidth: true
    }
}
