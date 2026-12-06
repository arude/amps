// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// One addon's page: what it is and what it contributes, a switch to enable
// it, and an editor for each of its settings.
ColumnLayout {
    id: root

    property Addon addon
    readonly property var pointNames: ({
            search_header: qsTr("search list headings"),
            search_item: qsTr("search results"),
            playlist_item: qsTr("playlist entries")
        })

    spacing: 16

    Label {
        text: root.addon ? qsTr("Version %1 by %2").arg(root.addon.version).arg(root.addon.author) + (root.addon.bundled ? qsTr(", bundled with amps") : "") : ""
        color: Theme.subdued
        font.pixelSize: Theme.fontSmall
    }
    Label {
        text: root.addon?.description ?? ""
        color: Theme.text
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
    }
    Label {
        readonly property var points: Object.keys(root.addon?.contributes ?? {})

        text: points.length === 0 ? qsTr("Builds no part of the window.") : qsTr("Builds the %1.").arg(points.map(point => root.pointNames[point] ?? point).join(", "))
        color: Theme.subdued
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
    }

    ToggleSwitch {
        id: enabledSwitch

        text: qsTr("Enabled")
        checked: root.addon?.enabled ?? false
        onToggled: root.addon.enabled = enabledSwitch.checked
        Layout.fillWidth: true
    }

    Rectangle {
        color: Theme.selected
        implicitHeight: 1
        Layout.fillWidth: true
    }

    Label {
        text: qsTr("Settings")
        color: Theme.text
        font.pixelSize: Theme.fontTitle
        font.bold: true
    }
    Label {
        visible: (root.addon?.settings.length ?? 0) === 0
        text: qsTr("This add-on has no settings.")
        color: Theme.subdued
    }

    Repeater {
        model: root.addon?.settings ?? []

        SettingEditor {
            enabled: root.addon?.enabled ?? false
            Layout.fillWidth: true
        }
    }
}
