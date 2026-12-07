///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
/// Helpers the search tests share: small catalogues written out by hand, and
/// the ids or titles of a list of entries, to compare in one go.
///
#pragma once

#include "media_entry.hpp"

#include <chrono>
#include <cstdint>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

namespace amps::test
{

///
/// An entry with the fields a search looks at.
///
/// \param id The entry's id.
/// \param title Its title.
/// \param artist Its artist.
/// \param album Its album.
/// \param kind Its kind.
/// \param day When it was added, as a day of December 2026.
/// \return The entry.
///
inline auto entry(
  const std::uint64_t id,
  std::string title,
  std::string artist = "Artist",
  std::string album = "Album",
  const media_kind kind = media_kind::audio,
  const unsigned day = 1) -> media_entry
{
  return media_entry{
    .id = id,
    .title = std::move(title),
    .artist = std::move(artist),
    .album = std::move(album),
    .kind = kind,
    .date_added = std::chrono::sys_days{std::chrono::year{2026} / 12 / std::chrono::day{day}},
  };
}

///
/// The ids of a list of entries.
///
/// \param entries The entries.
/// \return Their ids, in the same order.
///
inline auto ids(const std::vector<media_entry>& entries) -> std::vector<std::uint64_t>
{ return entries | std::views::transform(&media_entry::id) | std::ranges::to<std::vector>(); }

///
/// The titles of a list of entries.
///
/// \param entries The entries.
/// \return Their titles, in the same order.
///
inline auto titles(const std::vector<media_entry>& entries) -> std::vector<std::string>
{ return entries | std::views::transform(&media_entry::title) | std::ranges::to<std::vector>(); }

} // namespace amps::test
