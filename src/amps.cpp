///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "amps.hpp"

// CMakeLists.txt decides between CLI11's module and its headers, as main.cpp
// explains.
#if !(defined AMPS_CLI11_MODULE)
  #include <CLI/CLI.hpp>
#endif // #if !(defined AMPS_CLI11_MODULE)

#if (defined AMPS_CLI11_MODULE)
import cli11;
#endif // #if (defined AMPS_CLI11_MODULE)

namespace arude
{

///
///
auto amps::setup_cli(CLI::App& app) -> void
{ app.set_version_flag("--version", AMPS_VERSION); }

///
///
auto amps::run([[maybe_unused]] const int argc, [[maybe_unused]] char** argv) -> int
{
#if (defined AMPS_GUI)
  return gui_.run(argc, argv);
#else
  return 0;
#endif // #if (defined AMPS_GUI)
}

} // namespace arude
