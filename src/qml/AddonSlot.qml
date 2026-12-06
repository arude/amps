// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick

// A place in the UI an addon fills: loads the addon's QML for a contribution
// point and hands it the slot's properties. Shows nothing when the addon does
// not fill the point.
Item {
    id: root

    property Addon addon
    property string point
    property var entry: ({})
    property int row: -1
    property bool current
    property bool playing
    property bool hovered

    implicitHeight: (loader.item as Item)?.implicitHeight ?? 0

    Loader {
        id: loader

        anchors.fill: parent
        source: root.addon ? root.addon.contribution(root.point) : ""

        onLoaded: {
            const content = item as AddonItem;
            if (!content) {
                console.warn("Contribution to", root.point, "is not an AddonItem:", source);
                return;
            }
            content.addon = Qt.binding(() => root.addon);
            content.entry = Qt.binding(() => root.entry);
            content.row = Qt.binding(() => root.row);
            content.current = Qt.binding(() => root.current);
            content.playing = Qt.binding(() => root.playing);
            content.hovered = Qt.binding(() => root.hovered);
        }
    }
}
