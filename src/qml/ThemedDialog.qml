// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic
// Overlay is a template type. Qt 6.8's qmllint does not find it through the
// Basic style, so it is named from the templates, as Qt's own styles do.
import QtQuick.Templates as T

// A modal dialog in the theme's colours, centred over the window, with its
// title as a heading.
Dialog {
    id: root

    parent: T.Overlay.overlay
    anchors.centerIn: parent
    modal: true
    padding: 24
    topPadding: 8

    T.Overlay.modal: Rectangle {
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
