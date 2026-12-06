///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include "media_entry.hpp"

#include <cstddef>
#include <vector>

namespace amps
{

///
/// Makes up a media library to show in the GUI until a real one is hooked up.
/// The names are invented from word lists, and the result is the same on every
/// run and every platform.
///
/// \param count Number of entries to make.
/// \return The entries, with ids 1 to count in that order.
///
[[nodiscard]] auto make_dummy_catalogue(std::size_t count) -> std::vector<media_entry>;

} // namespace amps
