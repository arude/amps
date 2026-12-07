// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma Singleton

import QtQml

// The addons amps knows about, and which of them builds the items of each
// list. Dummy data for now: amps will get this from libarude's addon manager.
//
// Contribution points used so far:
//   search_header  The column headings above the search list.
//   search_item    One row of the search list.
//   playlist_item  One row of the playlist.
// An item contribution has an AddonItem as its root.
QtObject {
    id: root

    // The addon chosen to build search rows and the search header, and the
    // one chosen for playlist rows. Another enabled addon steps in when the
    // chosen one is disabled.
    property string search_items: "amps.classic_items"
    property string playlist_items: "amps.classic_items"

    // The contribution points the window cannot do without: a list has
    // nothing to draw its rows with once no enabled addon fills its point.
    readonly property var required_points: ["search_item", "playlist_item"]

    // What each contribution point builds, for the options dialog.
    readonly property var point_names: ({
            search_header: qsTr("search list headings"),
            search_item: qsTr("search results"),
            playlist_item: qsTr("playlist entries")
        })

    readonly property list<Addon> all: [
        Addon {
            addon_id: "amps.classic_items"
            name: qsTr("Classic rows")
            version: "0.1.0"
            author: "amps"
            bundled: true
            description: qsTr("Rows with cover art, title and artist, album and date added, like a music library.")
            contributes: ({
                    search_header: Qt.resolvedUrl("addons/classic_items/SearchHeader.qml"),
                    search_item: Qt.resolvedUrl("addons/classic_items/SearchItem.qml"),
                    playlist_item: Qt.resolvedUrl("addons/classic_items/PlaylistItem.qml")
                })
            settings: [
                AddonSetting {
                    key: "show_art"
                    label: qsTr("Show cover art")
                    value: true
                },
                AddonSetting {
                    key: "show_album"
                    label: qsTr("Show the album column")
                    description: qsTr("Hidden anyway when the list is too narrow.")
                    value: true
                },
                AddonSetting {
                    key: "date_style"
                    label: qsTr("Date added")
                    kind: "choice"
                    value: "short"
                    choices: ["short", "iso", "relative"]
                    choice_labels: [qsTr("Sep 23, 2026"), qsTr("2026-09-23"), qsTr("3 days ago")]
                }
            ]
        },
        Addon {
            addon_id: "amps.compact_items"
            name: qsTr("Compact rows")
            version: "0.1.0"
            author: "amps"
            bundled: true
            description: qsTr("One line per entry, to fit as many as possible on the screen.")
            contributes: ({
                    search_item: Qt.resolvedUrl("addons/compact_items/SearchItem.qml"),
                    playlist_item: Qt.resolvedUrl("addons/compact_items/PlaylistItem.qml")
                })
            settings: [
                AddonSetting {
                    key: "show_kind"
                    label: qsTr("Show an icon for the kind of media")
                    value: true
                },
                AddonSetting {
                    key: "show_duration"
                    label: qsTr("Show the duration")
                    value: true
                }
            ]
        },
        Addon {
            addon_id: "example.scrobbler"
            name: qsTr("Scrobbler")
            version: "0.3.2"
            author: qsTr("Example author")
            enabled: false
            description: qsTr("Reports what you play to a listening history service. A dummy: it contributes nothing and reports nowhere.")
            settings: [
                AddonSetting {
                    key: "user"
                    label: qsTr("User name")
                    kind: "text"
                    value: ""
                },
                AddonSetting {
                    key: "threshold"
                    label: qsTr("Report after")
                    kind: "number"
                    value: 50
                    from: 10
                    to: 100
                    unit: "%"
                },
                AddonSetting {
                    key: "videos"
                    label: qsTr("Report videos too")
                    value: false
                }
            ]
        }
    ]

    // The addon to fill a contribution point: the preferred one if it is
    // enabled and fills it, otherwise the first enabled addon that does, or
    // null when none does.
    function provider(point: string, preferred_id: string): Addon {
        let fallback = null;
        for (const addon of root.all) {
            if (!addon.enabled || addon.contribution(point) === "")
                continue;
            if (addon.addon_id === preferred_id)
                return addon;
            fallback = fallback ?? addon;
        }
        return fallback;
    }

    // The enabled addons that fill a contribution point.
    function providers(point: string): list<Addon> {
        return root.all.filter(addon => addon.enabled && addon.contribution(point) !== "");
    }

    // The required points an addon is the only enabled one to fill. While
    // there are any, it has to stay enabled.
    function needed_for(addon: Addon): var {
        return root.required_points.filter(point => addon.enabled && addon.contribution(point) !== "" && root.providers(point).length === 1);
    }

    // Whether an addon may be disabled: not while a required point depends
    // on it alone.
    function can_disable(addon: Addon): bool {
        return root.needed_for(addon).length === 0;
    }

    // Why an addon has to stay enabled, or an empty string when it need not.
    function needed_text(addon: Addon): string {
        const points = root.needed_for(addon);
        return points.length === 0 ? "" : qsTr("Stays enabled: no other enabled add-on builds the %1.").arg(points.map(point => root.point_name(point)).join(", "));
    }

    // What a contribution point builds, or its own name for one not listed.
    function point_name(point: string): string {
        return root.point_names[point] ?? point;
    }
}
