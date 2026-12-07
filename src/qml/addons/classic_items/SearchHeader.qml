// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Amps

// Column headings for SearchItem.qml; the two share their column rules.
AddonItem {
    id: root

    readonly property bool show_album: (addon?.setting("show_album") ?? true) && width > 560
    readonly property bool show_date: width > 420

    implicitHeight: 36

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        spacing: 16

        Heading {
            text: "#"
            Layout.preferredWidth: 24
            horizontalAlignment: Text.AlignRight
        }
        Heading {
            text: qsTr("Title")
            Layout.fillWidth: true
        }
        Heading {
            text: qsTr("Album")
            visible: root.show_album
            Layout.preferredWidth: Math.round(root.width * 0.24)
        }
        Heading {
            text: qsTr("Date added")
            visible: root.show_date
            Layout.preferredWidth: 104
        }
        Item {
            Layout.preferredWidth: 48
            implicitHeight: 16

            Icon {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                icon_name: "clock"
                size: 16
                color: Theme.subdued
            }
        }
    }

    component Heading: Label {
        color: Theme.subdued
        font.pixelSize: Theme.font_body
        elide: Text.ElideRight
    }
}
