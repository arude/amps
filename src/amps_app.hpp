///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#if (defined AMPS_GUI)
  #include "amps_gui.hpp"
#endif // #if (defined AMPS_GUI)

// Only taken by reference here; amps_app.cpp includes or imports CLI11 itself.
// CLI11's module exports CLI::App from its global module fragment, so this
// declares the same class whichever of the two main.cpp uses.
// NOLINTBEGIN(readability-identifier-naming): CLI11's names, not ours.
namespace CLI
{

class App;

} // namespace CLI
// NOLINTEND(readability-identifier-naming)

namespace amps
{

///
/// The application. main() sets up the command line, logging and threading,
/// and hands everything after that to run().
///
class amps_app final
{
public:
  ///
  /// Declares amps' command-line options and flags.
  ///
  /// \param app Parser to declare them on. The caller parses with it, before
  ///            logging is set up.
  ///
  static auto setup_cli(CLI::App& app) -> void;

  ///
  /// Runs amps until it is asked to quit.
  ///
  /// \param argc Number of entries in argv.
  /// \param argv Command-line arguments, the program name first. They must
  ///             outlive the call.
  /// \return The exit code for main() to return.
  ///
  [[nodiscard]] auto run(int argc, char** argv) -> int;

private:
#if (defined AMPS_GUI)
  amps_gui gui_;
#endif // #if (defined AMPS_GUI)
};

} // namespace amps
