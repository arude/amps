// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The editor for one addon setting, picked by its kind.
ColumnLayout {
    id: root

    required property AddonSetting modelData

    spacing: 4

    RowLayout {
        spacing: 16
        Layout.fillWidth: true

        Label {
            text: root.modelData.label
            color: Theme.text
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        ToggleSwitch {
            visible: root.modelData.kind === "bool"
            checked: root.modelData.value === true
            onToggled: root.modelData.value = checked
        }

        DarkComboBox {
            visible: root.modelData.kind === "choice"
            model: root.modelData.choice_labels
            currentIndex: root.modelData.choices.indexOf(root.modelData.value)
            Layout.preferredWidth: 200
            onActivated: index => root.modelData.value = root.modelData.choices[index]
        }

        TextField {
            visible: root.modelData.kind === "text"
            text: root.modelData.kind === "text" ? root.modelData.value : ""
            color: Theme.text
            Layout.preferredWidth: 200
            onEditingFinished: root.modelData.value = text
        }

        RowLayout {
            visible: root.modelData.kind === "number"
            spacing: 8

            Slider {
                id: number

                from: root.modelData.from
                to: root.modelData.to
                stepSize: 1
                value: root.modelData.kind === "number" ? root.modelData.value : 0
                Layout.preferredWidth: 160
                onMoved: root.modelData.value = value
            }
            Label {
                text: Math.round(number.value) + root.modelData.unit
                color: Theme.subdued
                Layout.preferredWidth: 40
            }
        }
    }

    Label {
        visible: root.modelData.description.length > 0
        text: root.modelData.description
        color: Theme.subdued
        font.pixelSize: Theme.font_small
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
    }
}
