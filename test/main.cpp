///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
/// The test runner's entry point, in place of Catch2's own, so that a Qt
/// application exists for the tests' whole run.
///

#include <catch2/catch_session.hpp>

#include <QCoreApplication>
#include <QLocale>

#if (defined _MSC_VER) && (defined _DEBUG)
  #include <crtdbg.h>
  #include <cstdlib>
  #include <initializer_list>
#endif // #if (defined _MSC_VER) && (defined _DEBUG)

auto main(int argc, char** argv) -> int
{
#if (defined _MSC_VER) && (defined _DEBUG)
  // A check in MSVC's debug runtime that fails, such as the standard library's
  // of a sort's comparison, opens a dialog and waits for someone to close it:
  // under CTest, until the test times out, with nothing in its output. Written
  // to stderr instead, the report shows in the output, and the test ends.
  for(const auto report_type : {_CRT_WARN, _CRT_ERROR, _CRT_ASSERT})
  {
    _CrtSetReportMode(report_type, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(report_type, _CRTDBG_FILE_STDERR);
  }
  _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif // #if (defined _MSC_VER) && (defined _DEBUG)

  // The search model hands its results back through the event loop, which
  // needs an application object.
  auto app = QCoreApplication{argc, argv};
  // Name order follows the locale, so the tests fix one rather than take the
  // machine's: under the C locale, Qt collates by code point.
  QLocale::setDefault(QLocale{QLocale::English, QLocale::UnitedStates});
  return Catch::Session{}.run(argc, argv);
}
