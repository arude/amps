// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// A modal dialog in the theme's colours, centred over the window, with its
// title as a heading.
Dialog {
    id: root

    parent: Overlay.overlay
    anchors.centerIn: parent
    modal: true
    padding: 24
    topPadding: 8

    Overlay.modal: Rectangle {
        color: "#b3000000"
    }

    background: Rectangle {
        color: Theme.popup
        radius: Theme.radius
    }

    header: Label {
        text: root.title
        color: Theme.text
        font.pixelSize: Theme.font_heading
        font.bold: true
        padding: 24
        bottomPadding: 8
    }
}
