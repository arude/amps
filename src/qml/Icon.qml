// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.impl

// One icon from icons/, tinted. IconImage is what Qt Quick Controls draw
// their own button icons with; the icons themselves are drawn in white.
IconImage {
    // IconImage's own name property is for icon themes, and final.
    property string icon_name
    property int size: 20

    width: size
    height: size
    sourceSize: Qt.size(size, size)
    source: Theme.icon(icon_name)
    color: Theme.text
}
