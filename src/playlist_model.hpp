///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#pragma once

#include "media_entry.hpp"

#include <QtQmlIntegration/qqmlintegration.h>
#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QModelIndex>
#include <QObject>
#include <QtTypes>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

#include <span>
#include <vector>

namespace amps
{

///
/// The playlist: the entries queued to play, and which of them is current.
///
/// Holds copies of the entries, so the library may change after they are
/// queued. Starts with a handful taken from the library, as dummy data.
///
class playlist_model final : public QAbstractListModel
{
  Q_OBJECT
  QML_NAMED_ELEMENT(PlaylistModel)
  QML_UNCREATABLE("amps_gui creates the playlist and hands it to Main.qml.")

  /// The row playing or paused, or -1 for none.
  Q_PROPERTY(int current_index READ current_index WRITE current_index NOTIFY current_changed)
  Q_PROPERTY(int count READ count NOTIFY count_changed)
  /// The length of every entry together, in seconds.
  Q_PROPERTY(qlonglong total_duration READ total_duration NOTIFY count_changed)
  /// The current entry, under the role names, or empty for none.
  Q_PROPERTY(QVariantMap current READ current NOTIFY current_changed)
  /// Up to upcoming_count entries after the current one, in order.
  Q_PROPERTY(QVariantList upcoming READ upcoming NOTIFY upcoming_changed)

public:
  /// How many entries upcoming lists.
  static constexpr auto upcoming_count = 3;

  ///
  /// Queues a few entries from the catalogue, the first of them current.
  ///
  /// \param catalogue The library that append() looks entries up in. Kept,
  ///                  not copied, so it must outlive the model.
  ///
  explicit playlist_model(std::span<const media_entry> catalogue);

  [[nodiscard]] auto rowCount(const QModelIndex& parent) const -> int override;
  [[nodiscard]] auto data(const QModelIndex& index, int role) const -> QVariant override;
  [[nodiscard]] auto roleNames() const -> QHash<int, QByteArray> override;

  [[nodiscard]] auto current_index() const -> int { return current_; }
  ///
  /// Makes another row current.
  ///
  /// \param row The row, or -1 for none. Anything else out of range is ignored.
  ///
  auto current_index(int row) -> void;
  [[nodiscard]] auto count() const -> int;
  [[nodiscard]] auto total_duration() const -> qlonglong;
  [[nodiscard]] auto current() const -> QVariantMap;
  [[nodiscard]] auto upcoming() const -> QVariantList;

  ///
  /// Queues a library entry at the end, making it current if nothing is.
  ///
  /// \param entry_id The entry's id in the catalogue.
  /// \return False if the catalogue has no such entry.
  ///
  Q_INVOKABLE bool append(qulonglong entry_id); // NOLINT(modernize-use-trailing-return-type): moc cannot parse one.

  ///
  /// Makes the next row current.
  ///
  /// \param wrap Whether to go from the last row back to the first.
  /// \return False if there was no next row, in which case nothing changes.
  ///
  Q_INVOKABLE bool next(bool wrap); // NOLINT(modernize-use-trailing-return-type): moc cannot parse one.

  ///
  /// Makes the previous row current.
  ///
  /// \return False if there was no previous row, in which case nothing changes.
  ///
  Q_INVOKABLE bool previous(); // NOLINT(modernize-use-trailing-return-type): moc cannot parse one.

signals:
  void current_changed();
  void count_changed();
  void upcoming_changed();

private:
  std::span<const media_entry> catalogue_;
  std::vector<media_entry> entries_;
  int current_ = -1;
};

} // namespace amps
