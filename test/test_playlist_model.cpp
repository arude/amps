///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "media_entry.hpp"
#include "media_roles.hpp"
#include "playlist_model.hpp"
#include "test/test_catalogue.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QSignalSpy>
#include <QString>
#include <QtTypes>
#include <QVariantMap>

#include <chrono>
#include <cstdint>
#include <format>
#include <utility>
#include <vector>

namespace
{

// 120 audio entries but for a playlist at index 37, each lasting ten seconds
// more than its index. A playlist made from it starts with every 37th entry
// that is not a playlist: ids 1, 75 and 112.
auto make_catalogue() -> std::vector<amps::media_entry>
{
  static constexpr auto size = std::uint64_t{120};
  static constexpr auto playlist_index = std::uint64_t{37};
  auto catalogue = std::vector<amps::media_entry>{};
  for(auto index = std::uint64_t{0}; index < size; ++index)
  {
    const auto kind = index == playlist_index ? amps::media_kind::playlist : amps::media_kind::audio;
    auto entry = amps::test::entry(index + 1, std::format("Entry {}", index + 1), "Artist", "Album", kind);
    entry.duration = std::chrono::seconds{static_cast<std::int64_t>(index) + 10};
    catalogue.push_back(std::move(entry));
  }
  return catalogue;
}

// A catalogue with nothing a playlist starts with.
auto playlists_only() -> std::vector<amps::media_entry>
{ return {amps::test::entry(1, "Only a playlist", "Various", "Mixes", amps::media_kind::playlist)}; }

// The id of the entry in a row of the model.
auto id_at(const amps::playlist_model& model, const int row) -> qulonglong
{ return model.data(model.index(row), std::to_underlying(amps::media_role::entry_id)).value<qulonglong>(); }

// The id of an entry as the model maps it.
auto id_of(const QVariantMap& entry) -> qulonglong
{ return entry.value(QStringLiteral("entry_id")).value<qulonglong>(); }

} // namespace

TEST_CASE("playlist_model starts with every 37th single entry of the catalogue")
{
  const auto catalogue = make_catalogue();
  const auto model = amps::playlist_model{catalogue};
  CHECK(model.count() == 3);
  CHECK(model.rowCount({}) == 3);
  CHECK(id_at(model, 0) == 1);
  CHECK(id_at(model, 1) == 75);
  CHECK(id_at(model, 2) == 112);
  CHECK(model.current_index() == 0);
  CHECK(model.roleNames() == amps::media_role_names());
  // A list has no children.
  CHECK(model.rowCount(model.index(0)) == 0);
}

TEST_CASE("playlist_model starts empty from a catalogue of playlists")
{
  const auto catalogue = playlists_only();
  const auto model = amps::playlist_model{catalogue};
  CHECK(model.count() == 0);
  CHECK(model.current_index() == -1);
  CHECK(model.current().isEmpty());
  CHECK(model.upcoming().isEmpty());
  CHECK(model.total_duration() == 0);
}

TEST_CASE("playlist_model gives nothing outside its rows")
{
  const auto catalogue = make_catalogue();
  const auto model = amps::playlist_model{catalogue};
  const auto title = std::to_underlying(amps::media_role::title);
  CHECK_FALSE(model.data({}, title).isValid());
  CHECK_FALSE(model.data(model.index(3), title).isValid());
  CHECK_FALSE(model.data(model.index(-1), title).isValid());
}

TEST_CASE("playlist_model sums the durations of its entries")
{
  const auto catalogue = make_catalogue();
  const auto model = amps::playlist_model{catalogue};
  // Ids 1, 75 and 112 are at indices 0, 74 and 111.
  CHECK(model.total_duration() == 10 + 84 + 121);
}

TEST_CASE("playlist_model moves the current entry only within range")
{
  const auto catalogue = make_catalogue();
  auto model = amps::playlist_model{catalogue};
  auto current_changed = QSignalSpy{&model, &amps::playlist_model::current_changed};
  auto upcoming_changed = QSignalSpy{&model, &amps::playlist_model::upcoming_changed};

  model.current_index(2);
  CHECK(model.current_index() == 2);
  CHECK(current_changed.count() == 1);
  CHECK(upcoming_changed.count() == 1);
  CHECK(id_of(model.current()) == 112);

  // The same row, and rows out of range, change nothing.
  model.current_index(2);
  model.current_index(3);
  model.current_index(-2);
  CHECK(model.current_index() == 2);
  CHECK(current_changed.count() == 1);

  // -1 is in range: it means no current entry.
  model.current_index(-1);
  CHECK(model.current_index() == -1);
  CHECK(model.current().isEmpty());
}

TEST_CASE("playlist_model lists up to three entries after the current one")
{
  const auto catalogue = make_catalogue();
  auto model = amps::playlist_model{catalogue};
  for(const auto id : {2, 3, 4})
  {
    REQUIRE(model.append(static_cast<qulonglong>(id)));
  }

  // Rows 1 to 3 of the six follow row 0.
  auto upcoming = model.upcoming();
  REQUIRE(upcoming.size() == amps::playlist_model::upcoming_count);
  CHECK(id_of(upcoming.front().toMap()) == 75);

  // Only the last row follows the one before it.
  model.current_index(model.count() - 2);
  upcoming = model.upcoming();
  REQUIRE(upcoming.size() == 1);
  CHECK(id_of(upcoming.front().toMap()) == 4);
}

TEST_CASE("playlist_model appends entries the catalogue holds")
{
  const auto catalogue = make_catalogue();
  auto model = amps::playlist_model{catalogue};
  auto count_changed = QSignalSpy{&model, &amps::playlist_model::count_changed};
  auto upcoming_changed = QSignalSpy{&model, &amps::playlist_model::upcoming_changed};

  REQUIRE(model.append(10));
  CHECK(model.count() == 4);
  CHECK(id_at(model, 3) == 10);
  CHECK(count_changed.count() == 1);
  // Row 3 is among the three after row 0.
  CHECK(upcoming_changed.count() == 1);

  REQUIRE(model.append(11));
  // Row 4 is not.
  CHECK(upcoming_changed.count() == 1);

  // Ids the catalogue does not hold are refused.
  CHECK_FALSE(model.append(0));
  CHECK_FALSE(model.append(121));
  CHECK(model.count() == 5);
}

TEST_CASE("playlist_model makes the first entry appended to it current")
{
  const auto catalogue = std::vector{
    amps::test::entry(1, "A playlist", "Various", "Mixes", amps::media_kind::playlist), amps::test::entry(2, "A song")};
  auto model = amps::playlist_model{catalogue};
  REQUIRE(model.current_index() == -1);
  REQUIRE(model.append(2));
  CHECK(model.current_index() == 0);
  CHECK(id_of(model.current()) == 2);
}

TEST_CASE("playlist_model moves to the next entry, and past the last only to wrap")
{
  const auto catalogue = make_catalogue();
  auto model = amps::playlist_model{catalogue};
  CHECK(model.next(false));
  CHECK(model.next(false));
  CHECK(model.current_index() == 2);
  CHECK_FALSE(model.next(false));
  CHECK(model.current_index() == 2);
  CHECK(model.next(true));
  CHECK(model.current_index() == 0);

  const auto none = playlists_only();
  auto empty = amps::playlist_model{none};
  CHECK_FALSE(empty.next(true));
}

TEST_CASE("playlist_model moves to the previous entry, but not before the first")
{
  const auto catalogue = make_catalogue();
  auto model = amps::playlist_model{catalogue};
  CHECK_FALSE(model.previous());
  model.current_index(2);
  CHECK(model.previous());
  CHECK(model.current_index() == 1);
}
