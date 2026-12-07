// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The drop-down under the search options button: the sort order, and which
// kinds of media to show. Changes apply at once.
Popup {
    id: root

    required property SearchModel search_model

    padding: 4
    implicitWidth: 220

    background: Rectangle {
        color: Theme.popup
        radius: 4
        border.color: Theme.selected
    }

    contentItem: ColumnLayout {
        spacing: 0

        SectionLabel {
            text: qsTr("Sort by")
        }
        SortOption {
            text: qsTr("Name")
            checked: root.search_model.order === "name"
            onClicked: root.search_model.order = "name"
        }
        SortOption {
            text: qsTr("Date added")
            checked: root.search_model.order === "date_added"
            onClicked: root.search_model.order = "date_added"
        }

        Rectangle {
            color: Theme.selected
            implicitHeight: 1
            Layout.fillWidth: true
            Layout.topMargin: 4
            Layout.bottomMargin: 4
        }

        SectionLabel {
            text: qsTr("Show")
        }
        KindOption {
            text: qsTr("Audio")
            icon_name: "audio"
            checked: root.search_model.show_audio
            onToggled: root.search_model.show_audio = checked
        }
        KindOption {
            text: qsTr("Video")
            icon_name: "video"
            checked: root.search_model.show_video
            onToggled: root.search_model.show_video = checked
        }
        KindOption {
            text: qsTr("Playlists")
            icon_name: "playlist"
            checked: root.search_model.show_playlists
            onToggled: root.search_model.show_playlists = checked
        }
    }

    component SectionLabel: Label {
        color: Theme.subdued
        font.pixelSize: Theme.font_small
        font.bold: true
        leftPadding: 12
        topPadding: 10
        bottomPadding: 6
    }

    // A choice of one; the chosen one is green with a tick, as in Spotify.
    component SortOption: AbstractButton {
        id: option

        implicitHeight: 40
        Layout.fillWidth: true

        background: Rectangle {
            radius: 2
            color: option.hovered ? Theme.selected : "transparent"
        }
        contentItem: RowLayout {
            Label {
                text: option.text
                color: option.checked ? Theme.accent : Theme.text
                leftPadding: 12
                Layout.fillWidth: true
            }
            Icon {
                visible: option.checked
                icon_name: "check"
                size: 16
                color: Theme.accent
                Layout.rightMargin: 12
            }
        }
    }

    // One of several, each on or off.
    component KindOption: CheckBox {
        id: check

        property string icon_name

        implicitHeight: 40
        leftPadding: 12
        Layout.fillWidth: true

        background: Rectangle {
            radius: 2
            color: check.hovered ? Theme.selected : "transparent"
        }
        indicator: Rectangle {
            x: check.width - width - 12
            y: (check.height - height) / 2
            width: 18
            height: 18
            radius: 3
            color: check.checked ? Theme.accent : "transparent"
            border.width: check.checked ? 0 : 2
            border.color: Theme.subdued

            Icon {
                anchors.centerIn: parent
                visible: check.checked
                icon_name: "check"
                size: 14
                color: "black"
            }
        }
        contentItem: RowLayout {
            spacing: 10

            Icon {
                icon_name: check.icon_name
                size: 16
                color: Theme.subdued
            }
            Label {
                text: check.text
                color: Theme.text
                Layout.fillWidth: true
            }
        }
    }
}
