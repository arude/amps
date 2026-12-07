///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
/// What search_model asks a search_backend for: search_request, and
/// search_order, the orders it can ask for.
///
#pragma once

#include "media_entry.hpp"

#include <cstdint>
#include <string>

namespace amps
{

///
/// The orders a search lists its matches in.
///
enum class search_order : std::uint8_t
{
  name,      ///< By title, A to Z, as the user's locale collates titles, ignoring case.
  date_added ///< By date added, newest first, and by title where the dates are equal.
};

///
/// One search of the library: the text to find, the kinds of entry to let
/// through, and the order to list the matches in.
///
/// Equal requests have the same matches in the same order. That is what lets
/// search_model drop a request that changes nothing, and lets a backend reuse
/// what it found for the previous request.
///
struct search_request
{
  ///
  /// The text to find in a title, an artist or an album, in UTF-8, trimmed and
  /// case-folded, so that a match ignores case. Empty matches every entry.
  ///
  std::string text;
  /// The order to list the matches in.
  search_order order = search_order::name;
  /// Whether audio entries match.
  bool audio = true;
  /// Whether video entries match.
  bool video = true;
  /// Whether playlists match.
  bool playlists = true;

  ///
  /// Whether entries of a kind may match.
  ///
  /// \param kind The kind.
  /// \return The flag for that kind.
  ///
  [[nodiscard]] auto shows(media_kind kind) const -> bool;

  /// Member by member.
  [[nodiscard]] auto operator==(const search_request& other) const -> bool = default;
};

///
///
inline auto search_request::shows(const media_kind kind) const -> bool
{
  switch(kind)
  {
  case media_kind::audio: return audio;
  case media_kind::video: return video;
  case media_kind::playlist: return playlists;
  }
  return false;
}

} // namespace amps
