///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "arude/exception.hpp"
#include "arude/log.hpp"
#include "arude/log_config.hpp"

// CMakeLists.txt decides between CLI11's module and its headers, by whether
// the toolchain can build modules. The two halves are apart because every
// include has to come before every import.
#if !(defined AMPS_CLI11_MODULE)
  #include <CLI/CLI.hpp>
#endif // #if !(defined AMPS_CLI11_MODULE)

#if (defined AMPS_GUI)
  #include <QCoreApplication>
  #include <QGuiApplication>
  #include <QObject>
  #include <QQmlApplicationEngine>
#endif // #if (defined AMPS_GUI)

#include <cstdio>

#if (defined AMPS_CLI11_MODULE)
import cli11;
#endif // #if (defined AMPS_CLI11_MODULE)

#if (defined AMPS_GUI)
namespace
{

///
/// Opens the main window and runs Qt's event loop until it is closed.
///
/// \param argc Number of entries in argv.
/// \param argv Command-line arguments, the program name first.
/// \return The event loop's exit code: 0 once the window is closed, 1 when
///         the QML fails to load.
///
auto run_window(int argc, char** argv) -> int;

} // namespace
#endif // #if (defined AMPS_GUI)

///
/// Parses the command line, then runs amps inside a log session.
///
/// \param argc Number of entries in argv.
/// \param argv Command-line arguments, the program name first.
/// \return 0 on success, and after --help or --version; CLI11's code for a
///         command line it rejects; 1 when amps fails, with the reason on
///         stderr.
///
auto main(const int argc, char** argv) -> int
{
  auto app = CLI::App{"Advanced Media Playlist System", "amps"};
  app.set_version_flag("--version", AMPS_VERSION);

  try
  {
    app.parse(argc, argv);

    auto session = arude::log_session::start(arude::log_config{});
    ARUDE_LOGI("amps", "amps {} starting", AMPS_VERSION);
#if (defined AMPS_GUI)
    const auto result = run_window(argc, argv);
#else
    const auto result = 0;
#endif // #if (defined AMPS_GUI)
    ARUDE_LOGI("amps", "amps shutting down");
    return result;
  }
  catch(const CLI::ParseError& error)
  {
    // Also how --help and --version end: CLI11 throws to stop parsing, and
    // exit() prints what was asked for and returns 0 for those two.
    return app.exit(error);
  }
  catch(const arude::exception<>& error)
  {
    std::fprintf(stderr, "%s\n", error.str().c_str());
    return 1;
  }
}

#if (defined AMPS_GUI)
namespace
{

///
///
auto run_window(const int argc, char** argv) -> int
{
  // QGuiApplication keeps a reference to its argc, so this copy has to
  // outlive it.
  auto app_argc = argc;
  auto app = QGuiApplication{app_argc, argv};

  auto engine = QQmlApplicationEngine{};
  QObject::connect(
    &engine,
    &QQmlApplicationEngine::objectCreationFailed,
    &app,
    [] { QCoreApplication::exit(1); },
    Qt::QueuedConnection);
  engine.loadFromModule("Amps", "Main");

  return QGuiApplication::exec();
}

} // namespace
#endif // #if (defined AMPS_GUI)
