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

auto main(int argc, char** argv) -> int
{
  // The search model hands its results back through the event loop, which
  // needs an application object.
  auto app = QCoreApplication{argc, argv};
  // Name order follows the locale, so the tests fix one rather than take the
  // machine's: under the C locale, Qt collates by code point.
  QLocale::setDefault(QLocale{QLocale::English, QLocale::UnitedStates});
  return Catch::Session{}.run(argc, argv);
}
