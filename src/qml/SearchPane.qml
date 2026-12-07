// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The left half: the main menu, the search options and the search box above
// the list of results. Typing searches from the third character on; the list
// loads more rows as it is scrolled, with no paging. Double-click or Enter
// queues a result on the playlist.
Rectangle {
    id: root

    required property SearchModel search_model
    required property PlaylistModel playlist_model
    readonly property Addon item_addon: Addons.provider("search_item", Addons.search_items)

    signal status_requested
    signal options_requested
    signal quit_requested
    signal queued(string title)

    color: Theme.panel
    radius: Theme.radius

    function queue(row: ItemRow) {
        if (row && root.playlist_model.append(row.model.entry_id))
            root.queued(row.model.title);
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.topMargin: Theme.padding
        anchors.leftMargin: Theme.gap
        anchors.rightMargin: Theme.gap
        spacing: Theme.gap

        RowLayout {
            spacing: Theme.gap
            Layout.leftMargin: Theme.gap
            Layout.rightMargin: Theme.gap

            IconButton {
                id: menu_button

                icon_name: "menu"
                icon_size: 22
                tip: qsTr("Menu")
                // Not over the menu it has just opened.
                ToolTip.visible: menu_button.hovered && !main_menu.visible
                onClicked: main_menu.visible ? main_menu.close() : main_menu.popup(menu_button, 0, menu_button.height + 4)

                DarkMenu {
                    id: main_menu

                    // A press on the button is left to the button, which
                    // closes the menu itself; otherwise the press would close
                    // it and the click open it again.
                    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent

                    DarkMenuItem {
                        text: qsTr("Status")
                        onTriggered: root.status_requested()
                    }
                    DarkMenuItem {
                        text: qsTr("Options…")
                        onTriggered: root.options_requested()
                    }
                    MenuSeparator {
                        contentItem: Rectangle {
                            implicitHeight: 1
                            color: Theme.selected
                        }
                    }
                    DarkMenuItem {
                        text: qsTr("Close")
                        onTriggered: root.quit_requested()
                    }
                }
            }

            AbstractButton {
                id: options_button

                readonly property bool filtered: !(root.search_model.show_audio && root.search_model.show_video && root.search_model.show_playlists)

                implicitHeight: 36
                leftPadding: 10
                rightPadding: 8
                focusPolicy: Qt.NoFocus
                ToolTip.visible: hovered && !search_options.visible
                ToolTip.delay: 600
                ToolTip.text: qsTr("Sort and filter the results")
                onClicked: search_options.visible ? search_options.close() : search_options.open()

                background: Rectangle {
                    radius: height / 2
                    color: options_button.down || search_options.visible ? Theme.selected : options_button.hovered ? Theme.hover : "transparent"
                }
                contentItem: Row {
                    spacing: 2

                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        icon_name: "sort"
                        color: options_button.filtered ? Theme.accent : options_button.hovered ? Theme.text : Theme.subdued
                    }
                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        icon_name: "chevron-down"
                        size: 16
                        color: options_button.hovered ? Theme.text : Theme.subdued
                    }
                }

                SearchOptions {
                    id: search_options

                    y: options_button.height + 4
                    // A press on the button is left to the button, as for
                    // the main menu.
                    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent
                    search_model: root.search_model
                }
            }

            SearchBox {
                id: search_box

                focus: true
                Layout.fillWidth: true
                onTextChanged: root.search_model.query = text
                Keys.onDownPressed: {
                    if (results.count > 0) {
                        results.currentIndex = Math.max(results.currentIndex, 0);
                        results.forceActiveFocus();
                    }
                }
            }
        }

        Label {
            text: !root.search_model.active ? "" : root.search_model.match_count === 1 ? qsTr("1 result") : qsTr("%1 results").arg(Format.count(root.search_model.match_count))
            visible: root.search_model.active && root.search_model.match_count >= 0
            color: Theme.subdued
            font.pixelSize: Theme.font_small
            Layout.leftMargin: Theme.padding
            Layout.topMargin: 4
        }

        ColumnLayout {
            visible: root.search_model.active && root.search_model.match_count > 0 && header.implicitHeight > 0
            spacing: 0
            Layout.fillWidth: true

            AddonSlot {
                id: header

                addon: root.item_addon
                point: "search_header"
                Layout.fillWidth: true
                Layout.preferredHeight: implicitHeight
            }
            Rectangle {
                color: Theme.divider
                implicitHeight: 1
                Layout.fillWidth: true
                Layout.leftMargin: Theme.gap
                Layout.rightMargin: Theme.gap
            }
        }

        ListView {
            id: results

            clip: true
            model: root.search_model
            currentIndex: -1
            boundsBehavior: Flickable.StopAtBounds
            keyNavigationEnabled: true
            highlightMoveDuration: 0
            Layout.fillWidth: true
            Layout.fillHeight: true

            ScrollBar.vertical: ThinScrollBar {}

            Keys.onReturnPressed: root.queue(currentItem as ItemRow)
            Keys.onEnterPressed: root.queue(currentItem as ItemRow)
            Keys.onUpPressed: event => {
                if (currentIndex <= 0)
                    search_box.forceActiveFocus();
                else
                    event.accepted = false;
            }

            delegate: ItemRow {
                id: row

                width: ListView.view.width
                addon: root.item_addon
                point: "search_item"
                selected: ListView.isCurrentItem
                onClicked: {
                    results.currentIndex = index;
                    results.forceActiveFocus();
                }
                onActivated: root.queue(row)
            }

            footer: Item {
                width: ListView.view.width
                height: Theme.padding
            }

            // The view keeps its current row number across a reset, which
            // would select whatever the new search put on that row.
            Connections {
                target: root.search_model

                function onModelReset() {
                    results.currentIndex = -1;
                }
            }

            Label {
                anchors.centerIn: parent
                width: parent.width - 2 * Theme.padding
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                visible: results.count === 0 && (!root.search_model.active || root.search_model.match_count === 0)
                color: Theme.subdued
                font.pixelSize: Theme.font_title
                text: !root.search_model.active ? qsTr("Type at least %1 characters to search.").arg(root.search_model.min_query_length) : qsTr("Nothing found for “%1”.").arg(root.search_model.query.trim())
            }
        }
    }
}
