// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// The options dialog, laid out as Double Commander's is: a tree of pages on
// the left, the chosen page on the right. Each addon has a page of its own
// under Add-ons. Changes apply at once; nothing is saved yet.
ThemedDialog {
    id: root

    // The tree, flattened: depth indents an entry under the one before.
    readonly property var pages: {
        const list = [
            { title: qsTr("General"), depth: 0, page: general_page, addon: null },
            { title: qsTr("Add-ons"), depth: 0, page: addons_page, addon: null }
        ];
        for (const addon of Addons.all)
            list.push({ title: addon.name, depth: 1, page: addon_page, addon: addon });
        return list;
    }
    readonly property var page: pages[tree.currentIndex] ?? pages[0]

    function show_addon(addon: Addon) {
        tree.currentIndex = pages.findIndex(entry => entry.addon === addon);
    }

    title: qsTr("Options")
    width: Math.min(860, parent.width - 64)
    height: Math.min(600, parent.height - 64)

    contentItem: RowLayout {
        spacing: 0

        ListView {
            id: tree

            model: root.pages
            currentIndex: 0
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            keyNavigationEnabled: true
            focus: true
            Layout.preferredWidth: 200
            Layout.fillHeight: true

            delegate: ItemDelegate {
                id: entry

                required property var modelData
                required property int index

                width: ListView.view.width
                implicitHeight: 36
                leftPadding: 12 + modelData.depth * 18
                highlighted: ListView.isCurrentItem
                onClicked: tree.currentIndex = index

                contentItem: Label {
                    text: entry.modelData.title
                    color: entry.highlighted ? Theme.text : Theme.subdued
                    font.bold: entry.highlighted
                    elide: Text.ElideRight
                    verticalAlignment: Text.AlignVCenter
                    opacity: entry.modelData.addon && !entry.modelData.addon.enabled ? 0.55 : 1
                }
                background: Rectangle {
                    radius: 4
                    color: entry.highlighted ? Theme.selected : entry.hovered ? Theme.hover : "transparent"
                }
            }
        }

        Rectangle {
            color: Theme.selected
            implicitWidth: 1
            Layout.fillHeight: true
            Layout.leftMargin: 16
            Layout.rightMargin: 24
        }

        ColumnLayout {
            spacing: 16
            Layout.fillWidth: true
            Layout.fillHeight: true

            Label {
                text: root.page.title
                color: Theme.text
                font.pixelSize: 20
                font.bold: true
            }

            ScrollView {
                clip: true
                contentWidth: availableWidth
                Layout.fillWidth: true
                Layout.fillHeight: true

                Loader {
                    width: parent.width
                    sourceComponent: root.page.page

                    // A cast rather than instanceof, which qmllint does not
                    // take to narrow the type of item.
                    onLoaded: {
                        const addon_page = item as AddonPage;
                        if (addon_page)
                            addon_page.addon = Qt.binding(() => root.page.addon);
                    }
                }
            }
        }
    }

    footer: Item {
        implicitHeight: 72

        PillButton {
            anchors.right: parent.right
            anchors.rightMargin: 24
            anchors.verticalCenter: parent.verticalCenter
            primary: true
            text: qsTr("Close")
            onClicked: root.close()
        }
    }

    Component {
        id: general_page

        GeneralPage {}
    }
    Component {
        id: addons_page

        AddonsPage {
            onAddon_opened: addon => root.show_addon(addon)
        }
    }
    Component {
        id: addon_page

        AddonPage {}
    }
}
