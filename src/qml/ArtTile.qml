// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick

// Placeholder cover art: a gradient in the entry's hue with an icon for its
// kind. Real thumbnails replace it once the library provides them.
Rectangle {
    id: root

    property int hue
    property string kind: "audio"
    property int size: 40

    implicitWidth: size
    implicitHeight: size
    radius: Math.max(2, size / 14)
    gradient: Gradient {
        GradientStop { position: 0; color: Theme.art_light(root.hue) }
        GradientStop { position: 1; color: Theme.art_dark(root.hue) }
    }

    Icon {
        anchors.centerIn: parent
        icon_name: root.kind
        size: Math.round(root.size * 0.42)
        opacity: 0.7
    }
}
