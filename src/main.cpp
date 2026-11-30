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

#include <cstdio>

auto main() -> int
{
  try
  {
    auto session = arude::log_session::start(arude::log_config{});
    ARUDE_LOGI("amps", "amps {} starting", AMPS_VERSION);
    ARUDE_LOGI("amps", "amps shutting down");
    return 0;
  }
  catch(const arude::exception<>& error)
  {
    std::fprintf(stderr, "%s\n", error.str().c_str());
    return 1;
  }
}
