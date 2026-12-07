// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick
import QtQuick.Controls.Basic

// A menu in the theme's colours.
Menu {
    padding: 4

    background: Rectangle {
        implicitWidth: 200
        color: Theme.popup
        radius: 4
        border.color: Theme.selected
    }
}
