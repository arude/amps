///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "dummy_player.hpp"
#include "media_entry.hpp"
#include "playlist_model.hpp"
#include "test/test_catalogue.hpp"
#include "test/wait_until.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QSignalSpy>

#include <chrono>
#include <cstdint>
#include <format>
#include <utility>
#include <vector>

namespace
{

// 75 audio entries, each lasting ten seconds more than its index. A playlist
// made from it starts with every 37th: rows of 10, 47 and 84 seconds.
auto make_catalogue() -> std::vector<amps::media_entry>
{
  static constexpr auto size = std::uint64_t{75};
  auto catalogue = std::vector<amps::media_entry>{};
  for(auto index = std::uint64_t{0}; index < size; ++index)
  {
    auto entry = amps::test::entry(index + 1, std::format("Entry {}", index + 1));
    entry.duration = std::chrono::seconds{static_cast<std::int64_t>(index) + 10};
    catalogue.push_back(std::move(entry));
  }
  return catalogue;
}

} // namespace

TEST_CASE("dummy_player starts paused at the start of the current entry")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  const auto player = amps::dummy_player{playlist};
  CHECK(player.duration() == 10);
  CHECK(player.position() == 0);
  CHECK_FALSE(player.playing());
  CHECK(player.volume() == 70);
  CHECK_FALSE(player.muted());
  CHECK_FALSE(player.shuffle());
  CHECK_FALSE(player.repeat());
}

TEST_CASE("dummy_player loads the entry the playlist moves to")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  player.position(5);
  auto duration_changed = QSignalSpy{&player, &amps::dummy_player::duration_changed};

  playlist.current_index(2);
  CHECK(player.duration() == 84);
  CHECK(player.position() == 0);
  CHECK(duration_changed.count() == 1);
}

TEST_CASE("dummy_player keeps position and volume in range")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  auto position_changed = QSignalSpy{&player, &amps::dummy_player::position_changed};
  auto volume_changed = QSignalSpy{&player, &amps::dummy_player::volume_changed};

  player.position(1000);
  CHECK(player.position() == 10);
  player.position(-5);
  CHECK(player.position() == 0);
  player.position(-1);
  CHECK(position_changed.count() == 2);

  player.volume(150);
  CHECK(player.volume() == 100);
  player.volume(-1);
  CHECK(player.volume() == 0);
  player.volume(0);
  CHECK(volume_changed.count() == 2);
}

TEST_CASE("dummy_player signals a setting only when it changes")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  auto muted_changed = QSignalSpy{&player, &amps::dummy_player::muted_changed};
  auto shuffle_changed = QSignalSpy{&player, &amps::dummy_player::shuffle_changed};
  auto repeat_changed = QSignalSpy{&player, &amps::dummy_player::repeat_changed};

  for(auto i = 0; i < 2; ++i)
  {
    player.muted(true);
    player.shuffle(true);
    player.repeat(true);
  }
  CHECK(player.muted());
  CHECK(player.shuffle());
  CHECK(player.repeat());
  CHECK(muted_changed.count() == 1);
  CHECK(shuffle_changed.count() == 1);
  CHECK(repeat_changed.count() == 1);
}

TEST_CASE("dummy_player plays and pauses")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  auto playing_changed = QSignalSpy{&player, &amps::dummy_player::playing_changed};

  player.toggle_playing();
  CHECK(player.playing());
  player.playing(true);
  player.toggle_playing();
  CHECK_FALSE(player.playing());
  CHECK(playing_changed.count() == 2);
}

TEST_CASE("dummy_player does not play without an entry")
{
  const auto catalogue =
    std::vector{amps::test::entry(1, "Only a playlist", "Various", "Mixes", amps::media_kind::playlist)};
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  CHECK(player.duration() == 0);
  player.playing(true);
  CHECK_FALSE(player.playing());
}

TEST_CASE("dummy_player stops when the playlist has no current entry")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  player.playing(true);
  playlist.current_index(-1);
  CHECK(player.duration() == 0);
  CHECK_FALSE(player.playing());
}

TEST_CASE("dummy_player plays the next entry from its start")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  player.position(4);

  player.next();
  CHECK(playlist.current_index() == 1);
  CHECK(player.duration() == 47);
  CHECK(player.position() == 0);
  CHECK(player.playing());
}

TEST_CASE("dummy_player stops after the last entry unless it repeats")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  playlist.current_index(2);
  player.playing(true);

  player.next();
  CHECK(playlist.current_index() == 2);
  CHECK_FALSE(player.playing());

  player.repeat(true);
  player.next();
  CHECK(playlist.current_index() == 0);
  CHECK(player.playing());
}

TEST_CASE("dummy_player shuffles to an entry other than the current one")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  player.shuffle(true);
  // The pick is random, so it is tried often enough that a repeat would show.
  for(auto i = 0; i < 20; ++i)
  {
    const auto before = playlist.current_index();
    player.next();
    CHECK(playlist.current_index() != before);
    CHECK(player.playing());
  }
}

TEST_CASE("dummy_player starts the entry again, or goes back within its first seconds")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  playlist.current_index(1);

  // More than three seconds in, it starts the entry again.
  player.position(5);
  player.previous();
  CHECK(playlist.current_index() == 1);
  CHECK(player.position() == 0);

  // Within them, it goes back an entry.
  player.position(2);
  player.previous();
  CHECK(playlist.current_index() == 0);

  // On the first entry it can only start again.
  player.position(2);
  player.previous();
  CHECK(playlist.current_index() == 0);
  CHECK(player.position() == 0);
}

// The player's clock ticks once a second in real time, so these two take a
// second each.
TEST_CASE("dummy_player counts the seconds while it plays")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  player.playing(true);
  CHECK(amps::test::wait_until([&player] -> bool { return player.position() == 1; }));
}

TEST_CASE("dummy_player moves on at the end of an entry")
{
  const auto catalogue = make_catalogue();
  auto playlist = amps::playlist_model{catalogue};
  auto player = amps::dummy_player{playlist};
  player.position(player.duration() - 1);
  player.playing(true);
  CHECK(amps::test::wait_until([&playlist] -> bool { return playlist.current_index() == 1; }));
  CHECK(player.playing());
}
