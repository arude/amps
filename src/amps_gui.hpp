///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include "media_entry.hpp"

#include <chrono>
#include <memory>
#include <optional>
#include <vector>

// Held through std::unique_ptr only, so Qt's headers stay in amps_gui.cpp and
// out of everything that includes this.
// NOLINTBEGIN(readability-identifier-naming): Qt's names, not ours.
class QGuiApplication;
class QQmlApplicationEngine;
// NOLINTEND(readability-identifier-naming)

namespace amps
{

// Held through std::unique_ptr only, for the same reason: they are QObjects,
// or hold Qt types.
class catalogue_search;
class dummy_player;
class playlist_model;
class search_model;

} // namespace amps

namespace amps
{

///
/// The Qt Quick user interface: Qt's application object, the QML engine and
/// the windows it loads, and the models behind them. The UI itself is QML, in
/// src/qml. For now the models hold dummy data and the player plays nothing.
///
class amps_gui final
{
public:
  // Both defined in amps_gui.cpp, where the Qt types are complete: the
  // constructor too, because it destroys the members it built if it throws.
  amps_gui();
  ~amps_gui();

  amps_gui(const amps_gui&) = delete;
  amps_gui(amps_gui&&) = delete;
  auto operator=(const amps_gui&) -> amps_gui& = delete;
  auto operator=(amps_gui&&) -> amps_gui& = delete;

  ///
  /// Opens the main window and runs Qt's event loop until it is closed.
  /// Call it once.
  ///
  /// \param argc Number of entries in argv.
  /// \param argv Command-line arguments, the program name first. Qt keeps
  ///             them, so they must outlive this object.
  /// \param quit_after How long after the window opens to quit, as though
  ///                   it had been closed. Unset, it waits for the window to
  ///                   be closed.
  /// \return The event loop's exit code: 0 once the window is closed, 1 when
  ///         the QML fails to load.
  ///
  [[nodiscard]] auto run(int argc, char** argv, std::optional<std::chrono::milliseconds> quit_after) -> int;

private:
  // Declared in this order because QGuiApplication keeps a reference to argc_,
  // the playlist and the search backend keep references to the catalogue, the
  // search model to the backend and the player to the playlist, and the
  // engine, whose QML uses all of them, has to go first.
  int argc_ = 0;
  std::unique_ptr<QGuiApplication> app_;
  std::vector<media_entry> catalogue_;
  std::unique_ptr<catalogue_search> search_backend_;
  std::unique_ptr<playlist_model> playlist_;
  std::unique_ptr<search_model> search_;
  std::unique_ptr<dummy_player> player_;
  std::unique_ptr<QQmlApplicationEngine> engine_;
};

} // namespace amps
