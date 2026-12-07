// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma Singleton

import QtQuick

// Colours, sizes and icons for the whole UI: a dark theme after Spotify's.
QtObject {
    readonly property color window: "#000000"
    readonly property color panel: "#121212"
    readonly property color elevated: "#1f1f1f"
    readonly property color popup: "#282828"
    readonly property color field: "#242424"
    readonly property color hover: "#2a2a2a"
    readonly property color selected: "#3e3e3e"
    readonly property color divider: "#2a2a2a"
    readonly property color track: "#4d4d4d"
    readonly property color text: "#ffffff"
    readonly property color subdued: "#b3b3b3"
    readonly property color muted: "#727272"
    readonly property color accent: "#1ed760"
    readonly property color accent_hover: "#3be477"

    readonly property int radius: 8
    readonly property int gap: 8
    readonly property int padding: 16

    readonly property int font_small: 12
    readonly property int font_body: 14
    readonly property int font_title: 16
    readonly property int font_heading: 24

    // Bound here, so it resolves against this file wherever icon() is called.
    readonly property url icon_root: Qt.resolvedUrl("icons/")

    // The URL of one of the icons in icons/, by name without the extension.
    function icon(name: string): url {
        return icon_root + name + ".svg";
    }

    // The two colours of the placeholder cover art for a hue of 0 to 359.
    function art_light(hue: int): color {
        return Qt.hsla(hue / 360, 0.55, 0.45, 1);
    }
    function art_dark(hue: int): color {
        return Qt.hsla(((hue + 40) % 360) / 360, 0.5, 0.18, 1);
    }
}
