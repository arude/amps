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

    required property SearchModel searchModel
    required property PlaylistModel playlistModel
    readonly property Addon itemAddon: Addons.provider("search_item", Addons.searchItems)

    signal statusRequested
    signal optionsRequested
    signal quitRequested
    signal queued(string title)

    color: Theme.panel
    radius: Theme.radius

    function queue(row: ItemRow) {
        if (row && root.playlistModel.append(row.model.entry_id))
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
                id: menuButton

                iconName: "menu"
                iconSize: 22
                tip: qsTr("Menu")
                // Not over the menu it has just opened.
                ToolTip.visible: menuButton.hovered && !mainMenu.visible
                onClicked: mainMenu.visible ? mainMenu.close() : mainMenu.popup(menuButton, 0, menuButton.height + 4)

                DarkMenu {
                    id: mainMenu

                    // A press on the button is left to the button, which
                    // closes the menu itself; otherwise the press would close
                    // it and the click open it again.
                    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent

                    DarkMenuItem {
                        text: qsTr("Status")
                        onTriggered: root.statusRequested()
                    }
                    DarkMenuItem {
                        text: qsTr("Options…")
                        onTriggered: root.optionsRequested()
                    }
                    MenuSeparator {
                        contentItem: Rectangle {
                            implicitHeight: 1
                            color: Theme.selected
                        }
                    }
                    DarkMenuItem {
                        text: qsTr("Close")
                        onTriggered: root.quitRequested()
                    }
                }
            }

            AbstractButton {
                id: optionsButton

                readonly property bool filtered: !(root.searchModel.show_audio && root.searchModel.show_video && root.searchModel.show_playlists)

                implicitHeight: 36
                leftPadding: 10
                rightPadding: 8
                focusPolicy: Qt.NoFocus
                ToolTip.visible: hovered && !searchOptions.visible
                ToolTip.delay: 600
                ToolTip.text: qsTr("Sort and filter the results")
                onClicked: searchOptions.visible ? searchOptions.close() : searchOptions.open()

                background: Rectangle {
                    radius: height / 2
                    color: optionsButton.down || searchOptions.visible ? Theme.selected : optionsButton.hovered ? Theme.hover : "transparent"
                }
                contentItem: Row {
                    spacing: 2

                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        iconName: "sort"
                        color: optionsButton.filtered ? Theme.accent : optionsButton.hovered ? Theme.text : Theme.subdued
                    }
                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        iconName: "chevron-down"
                        size: 16
                        color: optionsButton.hovered ? Theme.text : Theme.subdued
                    }
                }

                SearchOptions {
                    id: searchOptions

                    y: optionsButton.height + 4
                    // A press on the button is left to the button, as for
                    // the main menu.
                    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent
                    searchModel: root.searchModel
                }
            }

            SearchBox {
                id: searchBox

                focus: true
                Layout.fillWidth: true
                onTextChanged: root.searchModel.query = text
                Keys.onDownPressed: {
                    if (results.count > 0) {
                        results.currentIndex = Math.max(results.currentIndex, 0);
                        results.forceActiveFocus();
                    }
                }
            }
        }

        Label {
            text: !root.searchModel.active ? "" : root.searchModel.match_count === 1 ? qsTr("1 result") : qsTr("%1 results").arg(Format.count(root.searchModel.match_count))
            visible: root.searchModel.active
            color: Theme.subdued
            font.pixelSize: Theme.fontSmall
            Layout.leftMargin: Theme.padding
            Layout.topMargin: 4
        }

        ColumnLayout {
            visible: root.searchModel.active && root.searchModel.match_count > 0 && header.implicitHeight > 0
            spacing: 0
            Layout.fillWidth: true

            AddonSlot {
                id: header

                addon: root.itemAddon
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
            model: root.searchModel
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
                    searchBox.forceActiveFocus();
                else
                    event.accepted = false;
            }

            delegate: ItemRow {
                id: row

                width: ListView.view.width
                addon: root.itemAddon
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
                target: root.searchModel

                function onModelReset() {
                    results.currentIndex = -1;
                }
            }

            Label {
                anchors.centerIn: parent
                width: parent.width - 2 * Theme.padding
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                visible: results.count === 0
                color: Theme.subdued
                font.pixelSize: Theme.fontTitle
                text: !root.searchModel.active ? qsTr("Type at least %1 characters to search.").arg(root.searchModel.min_query_length) : qsTr("Nothing found for “%1”.").arg(root.searchModel.query.trim())
            }
        }
    }
}
