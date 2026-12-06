///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include <QtQmlIntegration/qqmlintegration.h>
#include <QObject>
#include <QTimer>
#include <QtTypes>

#include <functional>

namespace amps
{

// Only taken by reference here; the full type is in playlist_model.hpp.
class playlist_model;

///
/// A stand-in for the libmpv player: it plays nothing, but counts the position
/// up once a second and moves through the playlist, so the GUI has something
/// to show. The real player is to keep this interface.
///
class dummy_player final : public QObject
{
  Q_OBJECT
  QML_NAMED_ELEMENT(Player)
  QML_UNCREATABLE("amps_gui creates the player and hands it to Main.qml.")

  /// Whether it is playing rather than paused.
  Q_PROPERTY(bool playing READ playing WRITE playing NOTIFY playing_changed)
  /// Seconds into the current entry.
  Q_PROPERTY(qlonglong position READ position WRITE position NOTIFY position_changed)
  /// Length of the current entry in seconds, or 0 with nothing current.
  Q_PROPERTY(qlonglong duration READ duration NOTIFY duration_changed)
  /// 0 to 100.
  Q_PROPERTY(int volume READ volume WRITE volume NOTIFY volume_changed)
  /// Whether the sound is off, whatever the volume.
  Q_PROPERTY(bool muted READ muted WRITE muted NOTIFY muted_changed)
  /// Whether next() picks a random entry rather than the following one.
  Q_PROPERTY(bool shuffle READ shuffle WRITE shuffle NOTIFY shuffle_changed)
  /// Whether the end of the playlist wraps round to its start.
  Q_PROPERTY(bool repeat READ repeat WRITE repeat NOTIFY repeat_changed)

public:
  ///
  /// Starts paused, at the playlist's current entry.
  ///
  /// \param playlist Playlist to play from. Kept, so it must outlive the player.
  ///
  explicit dummy_player(playlist_model& playlist);

  /// Whether it is playing rather than paused.
  [[nodiscard]] auto playing() const -> bool { return playing_; }
  /// Plays or pauses. Ignored with nothing to play.
  auto playing(bool play) -> void;
  /// Seconds into the current entry.
  [[nodiscard]] auto position() const -> qlonglong { return position_; }
  ///
  /// Seeks within the current entry.
  ///
  /// \param seconds Where to, clamped to the entry.
  ///
  auto position(qlonglong seconds) -> void;
  /// Length of the current entry in seconds, or 0 with nothing current.
  [[nodiscard]] auto duration() const -> qlonglong { return duration_; }
  /// The volume, 0 to 100.
  [[nodiscard]] auto volume() const -> int { return volume_; }
  ///
  /// Sets the volume.
  ///
  /// \param percent 0 to 100, clamped.
  ///
  auto volume(int percent) -> void;
  /// Whether the sound is off.
  [[nodiscard]] auto muted() const -> bool { return muted_; }
  /// Turns the sound off or on again, keeping the volume.
  auto muted(bool mute) -> void;
  /// Whether next() picks a random entry.
  [[nodiscard]] auto shuffle() const -> bool { return shuffle_; }
  /// Turns shuffle on or off.
  auto shuffle(bool on) -> void;
  /// Whether the end of the playlist wraps round to its start.
  [[nodiscard]] auto repeat() const -> bool { return repeat_; }
  /// Turns repeat on or off.
  auto repeat(bool on) -> void;

  /// Plays if paused, pauses if playing.
  Q_INVOKABLE void toggle_playing(); // NOLINT(modernize-use-trailing-return-type): moc cannot parse one.

  /// Moves to the next entry, or a random one with shuffle on, and plays it.
  Q_INVOKABLE void next(); // NOLINT(modernize-use-trailing-return-type): moc cannot parse one.

  ///
  /// Restarts the current entry when more than a few seconds in, as most
  /// players do; moves to the previous entry otherwise.
  ///
  Q_INVOKABLE void previous(); // NOLINT(modernize-use-trailing-return-type): moc cannot parse one.

signals:
  /// It started or stopped playing.
  void playing_changed();
  /// The position moved, by playing or by seeking.
  void position_changed();
  /// Another entry with another length became current.
  void duration_changed();
  /// The volume changed.
  void volume_changed();
  /// It was muted or unmuted.
  void muted_changed();
  /// Shuffle was turned on or off.
  void shuffle_changed();
  /// Repeat was turned on or off.
  void repeat_changed();

private:
  auto tick() -> void;
  // Picks up the playlist's new current entry, from its start.
  auto load_current() -> void;

  std::reference_wrapper<playlist_model> playlist_;
  QTimer clock_;
  bool playing_ = false;
  qlonglong position_ = 0;
  qlonglong duration_ = 0;
  int volume_ = 70;
  bool muted_ = false;
  bool shuffle_ = false;
  bool repeat_ = false;
};

} // namespace amps
