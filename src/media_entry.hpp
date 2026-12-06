///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include <chrono>
#include <cstdint>
#include <string>

namespace amps
{

///
/// What a media entry is: a single audio or video file, or a playlist of them.
///
enum class media_kind : std::uint8_t
{
  audio,
  video,
  playlist
};

///
/// One entry of the media library, as the search list and the playlist show it.
///
/// A placeholder until the library is hooked up: art_hue stands in for cover
/// art, and a playlist is a single entry rather than the items it holds.
///
struct media_entry
{
  /// Unique within the library, from 1; 0 is no entry.
  std::uint64_t id = 0;
  /// Title, in UTF-8, as are the other strings.
  std::string title;
  /// Artist, or the channel for a video, or "Playlist" for a playlist.
  std::string artist;
  /// Album, or the season for a video, or the item count for a playlist.
  std::string album;
  /// What the entry is.
  media_kind kind = media_kind::audio;
  /// When the entry was added to the library.
  std::chrono::sys_days date_added;
  /// Length; for a playlist, of all its items together.
  std::chrono::seconds duration{0};
  /// The hue of the placeholder cover art, 0 to 359.
  int art_hue = 0;
};

} // namespace amps
