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
#include "test/test_catalogue.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <ranges>
#include <vector>

TEST_CASE("make_dummy_catalogue numbers its entries from one")
{
  static constexpr auto count = std::size_t{200};
  const auto catalogue = amps::make_dummy_catalogue(count);
  CHECK(
    amps::test::ids(catalogue) ==
    (std::views::iota(std::uint64_t{1}, std::uint64_t{count + 1}) | std::ranges::to<std::vector>()));
}

TEST_CASE("make_dummy_catalogue makes the same catalogue every time")
{
  static constexpr auto count = std::size_t{100};
  const auto first = amps::make_dummy_catalogue(count);
  const auto second = amps::make_dummy_catalogue(count);
  CHECK(
    std::ranges::equal(
      first,
      second,
      [](const amps::media_entry& lhs, const amps::media_entry& rhs) -> bool
      {
        return lhs.title == rhs.title &&
               lhs.artist == rhs.artist &&
               lhs.album == rhs.album &&
               lhs.kind == rhs.kind &&
               lhs.date_added == rhs.date_added &&
               lhs.duration == rhs.duration &&
               lhs.art_hue == rhs.art_hue;
      }));
}

TEST_CASE("make_dummy_catalogue keeps every entry within the ranges it draws from")
{
  using namespace std::chrono_literals;
  static constexpr auto newest = std::chrono::sys_days{std::chrono::year{2026} / 12 / 1};
  static constexpr auto oldest = newest - std::chrono::days{729};
  for(const auto& entry : amps::make_dummy_catalogue(1000))
  {
    CHECK_FALSE(entry.title.empty());
    CHECK_FALSE(entry.artist.empty());
    CHECK_FALSE(entry.album.empty());
    CHECK(entry.date_added >= oldest);
    CHECK(entry.date_added <= newest);
    CHECK(entry.art_hue >= 0);
    CHECK(entry.art_hue < 360);
    switch(entry.kind)
    {
    case amps::media_kind::audio:
      CHECK(entry.duration >= 120s);
      CHECK(entry.duration < 420s);
      break;
    case amps::media_kind::video:
      CHECK(entry.duration >= 180s);
      CHECK(entry.duration < 3600s);
      break;
    case amps::media_kind::playlist:
      CHECK(entry.artist == "Playlist");
      CHECK(entry.duration >= 8 * 150s);
      CHECK(entry.duration < 48 * 300s);
      break;
    }
  }
}

TEST_CASE("make_dummy_catalogue holds every kind of entry")
{
  const auto catalogue = amps::make_dummy_catalogue(1000);
  for(const auto kind : {amps::media_kind::audio, amps::media_kind::video, amps::media_kind::playlist})
  {
    CHECK(std::ranges::contains(catalogue, kind, &amps::media_entry::kind));
  }
}

TEST_CASE("make_dummy_catalogue can make an empty catalogue")
{ CHECK(amps::make_dummy_catalogue(0).empty()); }
