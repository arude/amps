///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "dummy_catalogue.hpp"
#include "media_entry.hpp"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <format>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace
{

inline constexpr auto adjectives =
  std::array<std::string_view, 24>{"Silent",  "Electric", "Golden",   "Broken",   "Midnight", "Hollow",
                                   "Crimson", "Velvet",   "Distant",  "Burning",  "Paper",    "Neon",
                                   "Wild",    "Frozen",   "Lonely",   "Restless", "Hidden",   "Fading",
                                   "Bright",  "Quiet",    "Northern", "Glass",    "Endless",  "Secret"};

inline constexpr auto nouns =
  std::array<std::string_view, 24>{"Harbour",  "Signals",  "Rivers",   "Engines",  "Satellites", "Gardens",
                                   "Echoes",   "Horizon",  "Lanterns", "Static",   "Tides",      "Mirrors",
                                   "Highways", "Embers",   "Thunder",  "Orchards", "Shadows",    "Letters",
                                   "Islands",  "Stations", "Weather",  "Wolves",   "Skylines",   "Dreams"};

inline constexpr auto first_names = std::array<std::string_view, 16>{
  "Mara",
  "Jonas",
  "Elin",
  "Tobias",
  "Noor",
  "Felix",
  "Ines",
  "Kasper",
  "Liv",
  "Oskar",
  "Yara",
  "Milan",
  "Ada",
  "Rafael",
  "Sanna",
  "Theo"};

inline constexpr auto last_names = std::array<std::string_view, 16>{
  "Lindqvist",
  "Okafor",
  "Brandt",
  "Moreau",
  "Halvorsen",
  "Castell",
  "Ivanova",
  "Weber",
  "Nakamura",
  "Quist",
  "Duarte",
  "Falk",
  "Rinaldi",
  "Sorensen",
  "Vale",
  "Achterberg"};

inline constexpr auto channels = std::array<std::string_view, 8>{
  "Studio Twelve",
  "Field Notes",
  "The Long Take",
  "Night Shift TV",
  "Open Road",
  "Small Rooms",
  "Wide Angle",
  "Archive Reel"};

inline constexpr auto mix_words = std::array<std::string_view, 8>{
  "Mix", "Rotation", "Favourites", "Road Trip", "Focus", "Evenings", "Workout", "Throwbacks"};

} // namespace

namespace amps
{

///
///
auto make_dummy_catalogue(const std::size_t count) -> std::vector<media_entry>
{
  // Seeded, and drawn from the engine directly: the standard distributions are
  // allowed to differ between implementations, the engine is not.
  auto engine = std::mt19937_64{20261206};
  const auto below = [&engine](const std::uint64_t bound) -> std::uint64_t { return engine() % bound; };
  const auto pick = [&below](const auto& words) -> std::string_view { return words.at(below(words.size())); };

  static constexpr auto newest = std::chrono::sys_days{std::chrono::year{2026} / 12 / 1};
  static constexpr auto days_back = std::uint64_t{730};

  auto entries = std::vector<media_entry>{};
  entries.reserve(count);
  for(auto id = std::uint64_t{1}; id <= count; ++id)
  {
    auto entry = media_entry{};
    entry.id = id;
    const auto roll = below(10);
    if(roll < 7)
    {
      entry.kind = media_kind::audio;
      entry.title = std::format("{} {}", pick(adjectives), pick(nouns));
      entry.artist = below(3) == 0 ? std::format("The {} {}", pick(adjectives), pick(nouns))
                                   : std::format("{} {}", pick(first_names), pick(last_names));
      entry.album = std::format("{} {}", pick(nouns), pick(nouns));
      entry.duration = std::chrono::seconds{120 + below(300)};
    }
    else if(roll < 9)
    {
      entry.kind = media_kind::video;
      entry.title = std::format("{} {} (Live)", pick(adjectives), pick(nouns));
      entry.artist = std::string{pick(channels)};
      entry.album = std::format("Season {}", 1 + below(5));
      entry.duration = std::chrono::seconds{180 + below(3420)};
    }
    else
    {
      const auto items = 8 + below(40);
      entry.kind = media_kind::playlist;
      entry.title = std::format("{} {}", pick(adjectives), pick(mix_words));
      entry.artist = "Playlist";
      entry.album = std::format("{} items", items);
      entry.duration = std::chrono::seconds{items * (150 + below(150))};
    }
    entry.date_added = newest - std::chrono::days{below(days_back)};
    entry.art_hue = static_cast<int>(below(360));
    entries.push_back(std::move(entry));
  }
  return entries;
}

} // namespace amps
