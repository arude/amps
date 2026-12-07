///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "dummy_player.hpp"
#include "playlist_model.hpp"

#include <QObject>
#include <QRandomGenerator>
#include <QString>
#include <QtTypes>
#include <QVariant>

#include <algorithm>
#include <chrono>

namespace amps
{

///
///
dummy_player::dummy_player(playlist_model& playlist)
  : playlist_{playlist}
{
  static constexpr auto tick_interval = std::chrono::seconds{1};
  clock_.setInterval(tick_interval);
  connect(&clock_, &QTimer::timeout, this, &dummy_player::tick);
  connect(&playlist, &playlist_model::current_changed, this, &dummy_player::load_current);
  load_current();
}

///
///
auto dummy_player::playing(const bool play) -> void
{
  if(play == playing_ || (play && duration_ == 0))
  {
    return;
  }
  playing_ = play;
  if(playing_)
  {
    clock_.start();
  }
  else
  {
    clock_.stop();
  }
  emit playing_changed();
}

///
///
auto dummy_player::position(const qlonglong seconds) -> void
{
  const auto clamped = std::clamp(seconds, qlonglong{0}, duration_);
  if(clamped == position_)
  {
    return;
  }
  position_ = clamped;
  emit position_changed();
}

///
///
auto dummy_player::volume(const int percent) -> void
{
  const auto clamped = std::clamp(percent, 0, 100);
  if(clamped == volume_)
  {
    return;
  }
  volume_ = clamped;
  emit volume_changed();
}

///
///
auto dummy_player::muted(const bool mute) -> void
{
  if(mute == muted_)
  {
    return;
  }
  muted_ = mute;
  emit muted_changed();
}

///
///
auto dummy_player::shuffle(const bool on) -> void
{
  if(on == shuffle_)
  {
    return;
  }
  shuffle_ = on;
  emit shuffle_changed();
}

///
///
auto dummy_player::repeat(const bool on) -> void
{
  if(on == repeat_)
  {
    return;
  }
  repeat_ = on;
  emit repeat_changed();
}

///
///
void dummy_player::toggle_playing()
{ playing(!playing_); }

///
///
void dummy_player::next()
{
  auto& playlist = playlist_.get();
  if(shuffle_ && playlist.count() > 1)
  {
    // Any row but the current one.
    const auto offset = QRandomGenerator::global()->bounded(1, playlist.count());
    playlist.current_index((playlist.current_index() + offset) % playlist.count());
  }
  else if(!playlist.next(repeat_))
  {
    playing(false);
    return;
  }
  // The same row again, as repeat gives with one entry, is not a change.
  position(0);
  playing(true);
}

///
///
void dummy_player::previous()
{
  static constexpr auto restart_after = qlonglong{3};
  if(position_ > restart_after || !playlist_.get().previous())
  {
    position(0);
  }
}

///
///
auto dummy_player::tick() -> void
{
  if(position_ + 1 >= duration_)
  {
    next();
    return;
  }
  position(position_ + 1);
}

///
///
auto dummy_player::load_current() -> void
{
  const auto seconds = playlist_.get().current().value(QStringLiteral("duration")).toLongLong();
  if(seconds != duration_)
  {
    duration_ = seconds;
    emit duration_changed();
  }
  position_ = 0;
  emit position_changed();
  if(duration_ == 0)
  {
    playing(false);
  }
}

} // namespace amps
