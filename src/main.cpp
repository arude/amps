///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "amps_app.hpp"
#include "arude/exception.hpp"
#include "arude/log.hpp"
#include "arude/log_config.hpp"

// CMakeLists.txt decides between CLI11's module and its headers, by whether
// the toolchain can build modules. The two halves are apart because every
// include has to come before every import.
#if !(defined AMPS_CLI11_MODULE)
  #include <CLI/CLI.hpp>
#endif // #if !(defined AMPS_CLI11_MODULE)

#include <cstdio>

#if (defined AMPS_CLI11_MODULE)
import cli11;
#endif // #if (defined AMPS_CLI11_MODULE)

///
/// Parses the command line, sets up logging, then hands over to amps::amps_app.
///
/// \param argc Number of entries in argv.
/// \param argv Command-line arguments, the program name first.
/// \return 0 on success, and after --help or --version; CLI11's code for a
///         command line it rejects; 1 when amps fails, with the reason on
///         stderr; otherwise what amps::amps_app::run() returns.
///
auto main(const int argc, char** argv) -> int
{
  auto cli = CLI::App{"Advanced Media Playlist System", "amps"};
  amps::amps_app::setup_cli(cli);

  try
  {
    cli.parse(argc, argv);

    auto session = arude::log_session::start(arude::log_config{});
    ARUDE_LOGI("amps", "amps {} starting", AMPS_VERSION);
    auto app = amps::amps_app{};
    const auto result = app.run(argc, argv);
    ARUDE_LOGI("amps", "amps shutting down");
    return result;
  }
  catch(const CLI::ParseError& error)
  {
    // Also how --help and --version end: CLI11 throws to stop parsing, and
    // exit() prints what was asked for and returns 0 for those two.
    return cli.exit(error);
  }
  catch(const arude::exception<>& error)
  {
    std::fprintf(stderr, "%s\n", error.str().c_str());
    return 1;
  }
}
