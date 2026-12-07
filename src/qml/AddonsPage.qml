// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The overview of addons: which builds the items of each list, and every
// addon with a switch to enable it.
ColumnLayout {
    id: root

    signal addon_opened(Addon addon)

    spacing: 16

    Label {
        text: qsTr("Item layout")
        color: Theme.text
        font.pixelSize: Theme.font_title
        font.bold: true
    }

    GridLayout {
        columns: 2
        columnSpacing: 16
        rowSpacing: 8
        Layout.fillWidth: true

        Label {
            text: qsTr("Search results")
            color: Theme.text
            Layout.fillWidth: true
        }
        ProviderBox {
            point: "search_item"
            chosen: Addons.search_items
            onChose: addon_id => Addons.search_items = addon_id
        }
        Label {
            text: qsTr("Playlist")
            color: Theme.text
            Layout.fillWidth: true
        }
        ProviderBox {
            point: "playlist_item"
            chosen: Addons.playlist_items
            onChose: addon_id => Addons.playlist_items = addon_id
        }
    }

    Label {
        text: qsTr("Installed")
        color: Theme.text
        font.pixelSize: Theme.font_title
        font.bold: true
        Layout.topMargin: 8
    }

    Repeater {
        model: Addons.all

        Rectangle {
            id: card

            required property Addon modelData

            radius: Theme.radius
            color: card_mouse.containsMouse ? Theme.selected : Theme.hover
            implicitHeight: card_row.implicitHeight + 24
            Layout.fillWidth: true

            MouseArea {
                id: card_mouse

                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: root.addon_opened(card.modelData)
            }

            RowLayout {
                id: card_row

                anchors.fill: parent
                anchors.margins: 12
                spacing: 12

                Rectangle {
                    implicitWidth: 40
                    implicitHeight: 40
                    radius: 4
                    color: Theme.field
                    Layout.alignment: Qt.AlignTop

                    Icon {
                        anchors.centerIn: parent
                        icon_name: "puzzle"
                        color: card.modelData.enabled ? Theme.accent : Theme.muted
                    }
                }

                ColumnLayout {
                    spacing: 2
                    Layout.fillWidth: true

                    RowLayout {
                        spacing: 8

                        Label {
                            text: card.modelData.name
                            color: Theme.text
                            font.bold: true
                        }
                        Label {
                            text: card.modelData.version
                            color: Theme.subdued
                            font.pixelSize: Theme.font_small
                        }
                        Label {
                            visible: card.modelData.bundled
                            text: qsTr("BUNDLED")
                            color: Theme.subdued
                            font.pixelSize: 10
                            font.bold: true
                            leftPadding: 6
                            rightPadding: 6
                            topPadding: 1
                            bottomPadding: 1
                            background: Rectangle {
                                radius: 2
                                color: "transparent"
                                border.color: Theme.muted
                            }
                        }
                    }
                    Label {
                        text: card.modelData.description
                        color: Theme.subdued
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                    }
                    Label {
                        readonly property string reason: Addons.needed_text(card.modelData)

                        visible: reason.length > 0
                        text: reason
                        color: Theme.muted
                        font.pixelSize: Theme.font_small
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                    }
                }

                ToggleSwitch {
                    id: enabled_switch

                    checked: card.modelData.enabled
                    // The last addon to build a list's rows cannot be turned off.
                    enabled: !card.modelData.enabled || Addons.can_disable(card.modelData)
                    onToggled: card.modelData.enabled = enabled_switch.checked
                    Layout.alignment: Qt.AlignTop
                }
            }
        }
    }

    // A choice among the enabled addons that fill a contribution point. It
    // shows the addon in use, which is another than the chosen one while the
    // chosen one is disabled.
    component ProviderBox: DarkComboBox {
        id: box

        property string point
        property string chosen

        signal chose(string addon_id)

        readonly property list<Addon> addons: Addons.providers(point)

        model: addons.map(addon => addon.name)
        // Not indexOfValue(), which runs before the model is filled.
        currentIndex: addons.indexOf(Addons.provider(point, chosen))
        Layout.preferredWidth: 220
        onActivated: index => box.chose(box.addons[index].addon_id)
    }
}
