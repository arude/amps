// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQml

// An addon as the UI sees it: what it is, whether it is enabled, the
// contribution points it fills, and its settings.
//
// A stand-in until amps loads addons through libarude: the fields follow what
// an addon manifest declares, and the contributions are the QML files the
// addon ships for each point.
QtObject {
    id: root

    property string addon_id
    property string name
    property string version
    property string author
    property string description
    // Shipped with amps rather than installed by the user.
    property bool bundled
    property bool enabled: true
    // Contribution point name to the URL of the QML file that fills it.
    property var contributes: ({})
    property list<AddonSetting> settings

    // The QML file for a contribution point, or an empty string.
    function contribution(point: string): string {
        return contributes[point] ?? "";
    }

    // The current value of a setting, or undefined for an unknown key.
    // Reading it from a binding re-evaluates the binding when it changes.
    function setting(key: string): var {
        for (const entry of root.settings) {
            if (entry.key === key)
                return entry.value;
        }
        return undefined;
    }
}
