// Copyright 2026 Adrian Rudin (arude).
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
// LICENSING.md for the alternative MIT license available by arrangement.

// Not part of the UI: windeployqt scans this file for the imports Qt makes at
// run time, which nothing in src/qml spells out, so that the Windows installer
// carries them too. Qt Quick Controls builds the ToolTip the attached property
// shows from QML of its own that imports QtQuick.Controls, where amps' QML
// imports only QtQuick.Controls.Basic.
import QtQml
import QtQuick.Controls

QtObject {}
