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
  std::uint64_t id = 0;
  std::string title;
  std::string artist;
  std::string album;
  media_kind kind = media_kind::audio;
  std::chrono::sys_days date_added;
  std::chrono::seconds duration{0};
  int art_hue = 0; // 0 to 359, the hue of the placeholder cover art.
};

} // namespace amps
