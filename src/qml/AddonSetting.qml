// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQml

// One setting an addon declares, which the options dialog shows an editor for.
QtObject {
    // Name the addon reads the value by, with Addon.setting().
    property string key
    property string label
    property string description
    // "bool", "choice", "text" or "number"; it picks the editor.
    property string kind: "bool"
    property var value
    // For "choice": the values, and the labels shown for them in the same order.
    property var choices: []
    property var choice_labels: []
    // For "number".
    property real from: 0
    property real to: 100
    property string unit
}
