// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic

// A combo box in the theme's colours. Its list reads as the search options
// do: the entry under the pointer is lighter, the chosen one green with a
// tick.
ComboBox {
    id: control

    delegate: ItemDelegate {
        id: option

        required property var model
        required property int index
        readonly property bool chosen: control.currentIndex === index

        width: ListView.view.width
        implicitHeight: 36
        leftPadding: 12
        rightPadding: 12
        highlighted: control.highlightedIndex === index

        contentItem: Item {
            Label {
                anchors.left: parent.left
                anchors.right: tick.left
                anchors.rightMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                text: option.model[control.textRole]
                color: option.chosen ? Theme.accent : Theme.text
                elide: Text.ElideRight
            }
            Icon {
                id: tick

                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: option.chosen
                icon_name: "check"
                size: 16
                color: Theme.accent
            }
        }
        background: Rectangle {
            radius: 2
            color: option.highlighted ? Theme.selected : "transparent"
        }
    }

    indicator: Icon {
        x: control.width - width - 10
        y: (control.height - height) / 2
        icon_name: "chevron-down"
        size: 16
        color: control.hovered || control.popup.visible ? Theme.text : Theme.subdued
        opacity: control.enabled ? 1 : 0.4
    }

    background: Rectangle {
        implicitWidth: 140
        implicitHeight: 36
        radius: 4
        color: control.down || control.popup.visible ? Theme.selected : control.hovered ? Theme.hover : Theme.field
        border.width: control.visualFocus ? 2 : 0
        border.color: Theme.text
    }

    popup: Popup {
        y: control.height + 4
        width: control.width
        // A long list scrolls rather than grow past this.
        height: Math.min(contentItem.implicitHeight + topPadding + bottomPadding, 320)
        padding: 4
        topMargin: 6
        bottomMargin: 6

        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: control.delegateModel
            currentIndex: control.highlightedIndex
            highlightMoveDuration: 0

            ScrollIndicator.vertical: ScrollIndicator {}
        }

        background: Rectangle {
            color: Theme.popup
            radius: 4
            border.color: Theme.selected
        }
    }
}
