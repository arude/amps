///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include <memory>

// Held through std::unique_ptr only, so Qt's headers stay in amps_gui.cpp and
// out of everything that includes this.
// NOLINTBEGIN(readability-identifier-naming): Qt's names, not ours.
class QGuiApplication;
class QQmlApplicationEngine;
// NOLINTEND(readability-identifier-naming)

namespace arude
{

///
/// The Qt Quick user interface: Qt's application object, the QML engine and
/// the main window it loads. The UI itself is QML, in src/qml.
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
  /// \return The event loop's exit code: 0 once the window is closed, 1 when
  ///         the QML fails to load.
  ///
  [[nodiscard]] auto run(int argc, char** argv) -> int;

private:
  // Declared in this order because QGuiApplication keeps a reference to argc_,
  // and the engine has to go before the application object.
  int argc_ = 0;
  std::unique_ptr<QGuiApplication> app_;
  std::unique_ptr<QQmlApplicationEngine> engine_;
};

} // namespace arude
