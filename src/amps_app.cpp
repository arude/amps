///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "amps_app.hpp"

// CMakeLists.txt decides between CLI11's module and its headers, as main.cpp
// explains.
#if !(defined AMPS_CLI11_MODULE)
  #include <CLI/CLI.hpp>
#endif // #if !(defined AMPS_CLI11_MODULE)

#include <chrono>
#include <cstdint>

#if (defined AMPS_CLI11_MODULE)
import cli11;
#endif // #if (defined AMPS_CLI11_MODULE)

namespace amps
{

///
///
auto amps_app::setup_cli(CLI::App& app, run_options& options) -> void
{
  app.set_version_flag("--version", AMPS_VERSION);

  // For the smoke test in CMakeLists.txt, which has to see the window open
  // and close again with nobody there to close it. The empty group hides it
  // from --help: it is of no use to anyone running amps by hand.
  app
    .add_option_function<std::uint32_t>(
      "--quit-after",
      [&options](const std::uint32_t milliseconds) -> void
      { options.quit_after = std::chrono::milliseconds{milliseconds}; },
      "Quit after this many milliseconds")
    ->group("");
}

///
///
auto amps_app::run(
  [[maybe_unused]] const int argc, [[maybe_unused]] char** argv, [[maybe_unused]] const run_options& options) -> int
{
#if (defined AMPS_GUI)
  return gui_.run(argc, argv, options.quit_after);
#else
  return 0;
#endif // #if (defined AMPS_GUI)
}

} // namespace amps
