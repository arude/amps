// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

import QtQuick

// The root type of an item contribution: one row of a list, built by an addon.
// AddonSlot sets these properties; the addon only draws. Hover, selection and
// clicks are the host's, so an item needs no mouse handling of its own.
Item {
    // The row's fields, under the model's role names: entry_id, title, artist,
    // album, kind ("audio", "video" or "playlist"), date_added (a date),
    // duration (seconds) and art_hue (0 to 359). Null for a moment while the
    // view destroys the row, so read it as entry?.title.
    property var entry: ({})
    // The row number, from 0.
    property int row: -1
    // The addon this item belongs to, for its settings.
    property Addon addon
    // In the playlist: whether this is the current entry, and whether it is
    // playing rather than paused.
    property bool current
    property bool playing
    property bool hovered

    implicitHeight: 56
}
