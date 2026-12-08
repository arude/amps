///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "amps_app.hpp"
#include "arude/exception_report.hpp"
#include "arude/log.hpp"
#include "arude/log_config.hpp"

// CMakeLists.txt decides between CLI11's module and its headers, by whether
// the toolchain can build modules. The two halves are apart because every
// include has to come before every import.
#if !(defined AMPS_CLI11_MODULE)
  #include <CLI/CLI.hpp>
#endif // #if !(defined AMPS_CLI11_MODULE)

#include <cstddef>
#include <cstdio>
#include <print>
#include <ranges>
#include <span>
#include <string>
#include <utility>
#include <vector>

#if (defined AMPS_CLI11_MODULE)
import cli11;
#endif // #if (defined AMPS_CLI11_MODULE)

namespace
{

///
/// Prints arude::exception_report() for the exception in flight to stderr.
/// Must be called from inside a catch handler. Never throws, so a catch
/// handler in main() can call it: if the report cannot be built or printed, a
/// fixed line says so instead.
///
auto print_exception_report() noexcept -> void
{
  try
  {
    std::println(stderr, "{}", arude::exception_report());
  }
  catch(...)
  {
    std::fputs("amps: failed to report an exception.\n", stderr);
  }
}

} // namespace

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
  try
  {
    auto cli = CLI::App{"Advanced Media Playlist System", "amps"};
    auto options = amps::amps_app::run_options{};
    amps::amps_app::setup_cli(cli, options);

    try
    {
      // Not cli.parse(argc, argv): CLI11 then indexes argv with a bound taken
      // from argc, and clang-analyzer-security.ArrayBound, unable to tie the
      // two together, reports a read past the end inside CLI11's header,
      // where no NOLINT here reaches. The span keeps the bound on this side.
      // CLI11 wants the arguments reversed and without the program name.
      auto args = std::span{argv, static_cast<std::size_t>(argc)} |
                  std::views::drop(1) |
                  std::views::reverse |
                  std::ranges::to<std::vector<std::string>>();
      cli.parse(std::move(args));
    }
    catch(const CLI::ParseError& error)
    {
      // Also how --help and --version end: CLI11 throws to stop parsing, and
      // exit() prints what was asked for and returns 0 for those two.
      return cli.exit(error);
    }

    const auto session = arude::log_session::start(arude::log_config{});
    ARUDE_LOGI("amps", "amps {} starting", AMPS_VERSION);
    auto app = amps::amps_app{};
    const auto result = app.run(argc, argv, options);
    ARUDE_LOGI("amps", "amps shutting down");
    return result;
  }
  catch(...)
  {
    print_exception_report();
    return 1;
  }
}
