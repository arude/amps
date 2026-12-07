///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include <QCoreApplication>
#include <QEventLoop>
#include <QTimer>

#include <chrono>
#include <functional>

namespace amps::test
{

///
/// Runs the event loop until done() holds, or five seconds have gone.
///
/// \param done Whether what the test waits for has happened.
/// \return What done() returns last: false if five seconds were not enough.
///
inline auto wait_until(const std::function<bool()>& done) -> bool
{
  static constexpr auto patience = std::chrono::seconds{5};
  auto timeout = QTimer{};
  timeout.setSingleShot(true);
  timeout.start(patience);
  while(!done() && timeout.isActive())
  {
    QCoreApplication::processEvents(QEventLoop::WaitForMoreEvents);
  }
  return done();
}

} // namespace amps::test
