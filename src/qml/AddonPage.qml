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

    spacing: 16

    Label {
        text: root.addon ? qsTr("Version %1 by %2").arg(root.addon.version).arg(root.addon.author) + (root.addon.bundled ? qsTr(", bundled with amps") : "") : ""
        color: Theme.subdued
        font.pixelSize: Theme.font_small
    }
    Label {
        text: root.addon?.description ?? ""
        color: Theme.text
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
    }
    Label {
        readonly property var points: Object.keys(root.addon?.contributes ?? {})

        text: points.length === 0 ? qsTr("Builds no part of the window.") : qsTr("Builds the %1.").arg(points.map(point => Addons.point_name(point)).join(", "))
        color: Theme.subdued
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
    }

    ToggleSwitch {
        id: enabled_switch

        text: qsTr("Enabled")
        checked: root.addon?.enabled ?? false
        // The last addon to build a list's rows cannot be turned off.
        enabled: root.addon ? !root.addon.enabled || Addons.can_disable(root.addon) : false
        onToggled: root.addon.enabled = enabled_switch.checked
        Layout.fillWidth: true
    }
    Label {
        readonly property string reason: root.addon ? Addons.needed_text(root.addon) : ""

        visible: reason.length > 0
        text: reason
        color: Theme.subdued
        font.pixelSize: Theme.font_small
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
        Layout.topMargin: -8
    }

    Rectangle {
        color: Theme.selected
        implicitHeight: 1
        Layout.fillWidth: true
    }

    Label {
        text: qsTr("Settings")
        color: Theme.text
        font.pixelSize: Theme.font_title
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
