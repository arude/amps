// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

pragma Singleton

import QtQml

// Text formatting shared by the UI and by addons.
QtObject {
    function pad(value: int): string {
        return value < 10 ? "0" + value : String(value);
    }

    // 3:07, or 1:02:07 from an hour up.
    function duration(seconds: real): string {
        const total = Math.max(0, Math.floor(seconds));
        const hours = Math.floor(total / 3600);
        const minutes = Math.floor(total % 3600 / 60);
        const rest = total % 60;
        return hours > 0 ? hours + ":" + pad(minutes) + ":" + pad(rest) : minutes + ":" + pad(rest);
    }

    // 1 h 42 min, or 34 min under an hour.
    function long_duration(seconds: real): string {
        const minutes = Math.round(Math.max(0, seconds) / 60);
        const hours = Math.floor(minutes / 60);
        return hours > 0 ? qsTr("%1 h %2 min").arg(hours).arg(minutes % 60) : qsTr("%1 min").arg(minutes);
    }

    // A date in one of three styles: "short" (Sep 23, 2026), "iso"
    // (2026-09-23) or "relative" (3 days ago).
    function date(value: date, style: string): string {
        if (style === "iso")
            return Qt.formatDate(value, "yyyy-MM-dd");
        if (style === "relative") {
            const days = Math.floor((Date.now() - value.getTime()) / 86400000);
            if (days < 1)
                return qsTr("Today");
            if (days < 2)
                return qsTr("Yesterday");
            if (days < 14)
                return qsTr("%1 days ago").arg(days);
            if (days < 60)
                return qsTr("%1 weeks ago").arg(Math.floor(days / 7));
            if (days < 730)
                return qsTr("%1 months ago").arg(Math.floor(days / 30));
            return qsTr("%1 years ago").arg(Math.floor(days / 365));
        }
        return Qt.formatDate(value, "MMM d, yyyy");
    }

    // 1,234 with the locale's grouping.
    function count(value: int): string {
        return Number(value).toLocaleString(Qt.locale(), "f", 0);
    }
}
