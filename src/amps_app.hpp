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

#include <chrono>
#include <optional>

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
  /// What the command line asks of run(), beyond what Qt reads from argv.
  ///
  struct run_options
  {
    /// How long after start-up to quit, as though asked to. Unset, amps runs
    /// until it is asked to quit.
    std::optional<std::chrono::milliseconds> quit_after;
  };

  ///
  /// Declares amps' command-line options and flags.
  ///
  /// \param app Parser to declare them on. The caller parses with it, before
  ///            logging is set up.
  /// \param options Where the parser stores the options it reads. Kept by
  ///                reference, so it must outlive the parse.
  ///
  static auto setup_cli(CLI::App& app, run_options& options) -> void;

  ///
  /// Runs amps until it is asked to quit.
  ///
  /// \param argc Number of entries in argv.
  /// \param argv Command-line arguments, the program name first. They must
  ///             outlive the call.
  /// \param options The options setup_cli() had the parser read.
  /// \return The exit code for main() to return.
  ///
  [[nodiscard]] auto run(int argc, char** argv, const run_options& options) -> int;

private:
#if (defined AMPS_GUI)
  amps_gui gui_;
#endif // #if (defined AMPS_GUI)
};

} // namespace amps
