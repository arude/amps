// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick

// A place in the UI an addon fills: loads the addon's QML for a contribution
// point and hands it this slot, which the item reads the row from. Shows
// nothing when the addon does not fill the point.
Item {
    id: root

    property Addon addon
    property string point
    property var entry: ({})
    property int row: -1
    property bool current
    property bool playing
    property bool hovered
    // The QML file that fills the point, or empty when the addon does not.
    readonly property string source: root.addon ? root.addon.contribution(root.point) : ""

    implicitHeight: (loader.item as Item)?.implicitHeight ?? 0

    // The item is created with the slot in hand, as an initial property, so
    // its bindings are evaluated once and against the real row. Setting its
    // properties after it has loaded would build every row twice.
    function load() {
        if (root.source === "")
            loader.source = "";
        else
            loader.setSource(root.source, {
                slot: root
            });
    }

    // Not before the slot is complete: the first value of source arrives
    // while its other properties are still unset.
    onSourceChanged: {
        if (loader.armed)
            root.load();
    }
    Component.onCompleted: {
        loader.armed = true;
        root.load();
    }

    Loader {
        id: loader

        property bool armed: false

        anchors.fill: parent

        onLoaded: {
            if (!(item instanceof AddonItem))
                console.warn("Contribution to", root.point, "is not an AddonItem:", source);
        }
    }
}
