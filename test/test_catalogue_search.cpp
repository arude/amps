///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///

#include "catalogue_search.hpp"
#include "dummy_catalogue.hpp"
#include "media_entry.hpp"
#include "search_request.hpp"
#include "test/test_catalogue.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stop_token>
#include <string>
#include <tuple>
#include <vector>

namespace
{

// Never stopped.
auto never() -> std::stop_token
{ return {}; }

// Every match of a request, in its order.
auto all_rows(amps::catalogue_search& search, const amps::search_request& request) -> std::vector<amps::media_entry>
{ return search.rows(request, 0, std::numeric_limits<std::size_t>::max(), never()); }

} // namespace

TEST_CASE("catalogue_search finds the text in a title, an artist or an album")
{
  const auto catalogue = std::vector{
    amps::test::entry(1, "Harbour Lights"),
    amps::test::entry(2, "Static", "The Harbour Band"),
    amps::test::entry(3, "Glass", "Noor", "HARBOUR SIDE"),
    amps::test::entry(4, "Embers"),
  };
  auto search = amps::catalogue_search{catalogue};
  const auto request = amps::search_request{.text = "harbour"};

  CHECK(search.count(request, never()) == 3);
  CHECK(amps::test::titles(all_rows(search, request)) == std::vector<std::string>{"Glass", "Harbour Lights", "Static"});
}

TEST_CASE("catalogue_search ignores case beyond ASCII")
{
  const auto catalogue = std::vector{amps::test::entry(1, "ÉCLAT DU SOIR"), amps::test::entry(2, "Eclat")};
  auto search = amps::catalogue_search{catalogue};

  // The request's text comes case-folded, as search_model folds it.
  CHECK(amps::test::ids(all_rows(search, {.text = "éclat"})) == std::vector<std::uint64_t>{1});
}

TEST_CASE("catalogue_search does not match across fields")
{
  const auto catalogue = std::vector{amps::test::entry(1, "Paper", "Moon", "Tides")};
  auto search = amps::catalogue_search{catalogue};

  CHECK(search.count({.text = "per moon"}, never()) == 0);
  CHECK(search.count({.text = "rmo"}, never()) == 0);
  CHECK(search.count({.text = "moon"}, never()) == 1);
}

TEST_CASE("catalogue_search sorts by name as the locale collates, ignoring case")
{
  const auto catalogue = std::vector{
    amps::test::entry(1, "zebra"),
    amps::test::entry(2, "Émile"),
    amps::test::entry(3, "apple"),
    amps::test::entry(4, "Echo"),
    amps::test::entry(5, "eagle"),
  };
  auto search = amps::catalogue_search{catalogue};

  // Compared by code point, as QString::compare() does, É would come after z.
  CHECK(
    amps::test::titles(all_rows(search, {})) == std::vector<std::string>{"apple", "eagle", "Echo", "Émile", "zebra"});
}

TEST_CASE("catalogue_search sorts by date added, newest first, then by name")
{
  const auto catalogue = std::vector{
    amps::test::entry(1, "Bravo", "Artist", "Album", amps::media_kind::audio, 3),
    amps::test::entry(2, "Delta", "Artist", "Album", amps::media_kind::audio, 5),
    amps::test::entry(3, "Alpha", "Artist", "Album", amps::media_kind::audio, 3),
    amps::test::entry(4, "Charlie", "Artist", "Album", amps::media_kind::audio, 1),
  };
  auto search = amps::catalogue_search{catalogue};

  CHECK(
    amps::test::titles(all_rows(search, {.text = {}, .order = amps::search_order::date_added})) ==
    std::vector<std::string>{"Delta", "Alpha", "Bravo", "Charlie"});
}

TEST_CASE("catalogue_search lets through only the kinds asked for")
{
  const auto catalogue = std::vector{
    amps::test::entry(1, "Song", "Artist", "Album", amps::media_kind::audio),
    amps::test::entry(2, "Clip", "Artist", "Album", amps::media_kind::video),
    amps::test::entry(3, "Mix", "Artist", "Album", amps::media_kind::playlist),
  };
  auto search = amps::catalogue_search{catalogue};

  CHECK(amps::test::ids(all_rows(search, {.text = {}, .audio = false})) == std::vector<std::uint64_t>{2, 3});
  CHECK(amps::test::ids(all_rows(search, {.text = {}, .video = false})) == std::vector<std::uint64_t>{3, 1});
  CHECK(amps::test::ids(all_rows(search, {.text = {}, .playlists = false})) == std::vector<std::uint64_t>{2, 1});
  CHECK(search.count({.text = {}, .audio = false, .video = false, .playlists = false}, never()) == 0);
}

TEST_CASE("catalogue_search pages through the matches")
{
  const auto catalogue = std::vector{
    amps::test::entry(1, "A"),
    amps::test::entry(2, "B"),
    amps::test::entry(3, "C"),
    amps::test::entry(4, "D"),
    amps::test::entry(5, "E"),
  };
  auto search = amps::catalogue_search{catalogue};

  CHECK(amps::test::ids(search.rows({}, 0, 2, never())) == std::vector<std::uint64_t>{1, 2});
  CHECK(amps::test::ids(search.rows({}, 2, 2, never())) == std::vector<std::uint64_t>{3, 4});
  CHECK(amps::test::ids(search.rows({}, 4, 2, never())) == std::vector<std::uint64_t>{5});
  CHECK(search.rows({}, 5, 2, never()).empty());
  CHECK(search.rows({}, 9, 2, never()).empty());
}

TEST_CASE("catalogue_search finds the same as a fresh search, whatever it searched before")
{
  const auto catalogue = amps::make_dummy_catalogue(3000);
  auto search = amps::catalogue_search{catalogue};

  // Narrowing, widening, and changing order and kinds on the way, each
  // compared with a search that has seen nothing before.
  const auto requests = std::vector<amps::search_request>{
    {.text = "mid"},
    {.text = "midn"},
    {.text = "midnight h"},
    {.text = "midnight h", .order = amps::search_order::date_added},
    {.text = "night", .order = amps::search_order::date_added, .video = false},
    {.text = "nigh", .audio = false},
    {.text = "zzz"},
    {.text = "zzzz"},
    {.text = ""},
  };
  for(const auto& request : requests)
  {
    INFO("text: " << request.text);
    auto fresh = amps::catalogue_search{catalogue};
    CHECK(search.count(request, never()) == fresh.count(request, never()));
    CHECK(amps::test::ids(all_rows(search, request)) == amps::test::ids(all_rows(fresh, request)));
  }
}

TEST_CASE("catalogue_search keeps its last result through a stopped call")
{
  const auto catalogue = amps::make_dummy_catalogue(3000);
  auto search = amps::catalogue_search{catalogue};
  auto fresh = amps::catalogue_search{catalogue};
  const auto mid = amps::search_request{.text = "mid"};
  const auto glass = amps::search_request{.text = "glass"};
  const auto expected = all_rows(fresh, mid);
  REQUIRE(all_rows(search, mid).size() == expected.size());

  auto stop = std::stop_source{};
  stop.request_stop();
  std::ignore = search.count(glass, stop.get_token());

  CHECK(amps::test::ids(all_rows(search, mid)) == amps::test::ids(expected));
  CHECK(amps::test::ids(all_rows(search, glass)) == amps::test::ids(all_rows(fresh, glass)));
}
