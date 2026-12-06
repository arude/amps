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
#include <QString>
#include <QVariant>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace amps
{

///
/// The search list: the library entries matching a query, filtered by kind and
/// sorted by name or by date added.
///
/// A query shorter than min_query_length() matches nothing, so the list stays
/// empty until the third character. The matches are computed in full on every
/// change, but the list grows to them in batches as the view scrolls, through
/// canFetchMore() and fetchMore(), so a view never creates rows nobody sees.
///
class search_model final : public QAbstractListModel
{
  Q_OBJECT
  QML_NAMED_ELEMENT(SearchModel)
  QML_UNCREATABLE("amps_gui creates the search model and hands it to Main.qml.")

  /// The text to search for, in titles, artists and albums, ignoring case.
  Q_PROPERTY(QString query READ query WRITE query NOTIFY query_changed)
  /// The sort order: "name", A to Z, or "date_added", newest first.
  Q_PROPERTY(QString order READ order WRITE order NOTIFY order_changed)
  Q_PROPERTY(bool show_audio READ show_audio WRITE show_audio NOTIFY filter_changed)
  Q_PROPERTY(bool show_video READ show_video WRITE show_video NOTIFY filter_changed)
  Q_PROPERTY(bool show_playlists READ show_playlists WRITE show_playlists NOTIFY filter_changed)
  /// Whether the query is long enough to search with.
  Q_PROPERTY(bool active READ active NOTIFY query_changed)
  /// The number of matches, of which rowCount() may so far show fewer.
  Q_PROPERTY(int match_count READ match_count NOTIFY match_count_changed)
  Q_PROPERTY(int min_query_length READ min_query_length CONSTANT)

public:
  /// Rows added to the list each time the view asks for more.
  static constexpr auto batch_size = std::size_t{50};

  ///
  /// Starts with an empty query, sorted by name, showing every kind.
  ///
  /// \param catalogue The library to search. Kept, not copied, so it must
  ///                  outlive the model and must not change under it.
  ///
  explicit search_model(std::span<const media_entry> catalogue);

  [[nodiscard]] auto rowCount(const QModelIndex& parent) const -> int override;
  [[nodiscard]] auto data(const QModelIndex& index, int role) const -> QVariant override;
  [[nodiscard]] auto roleNames() const -> QHash<int, QByteArray> override;
  [[nodiscard]] auto canFetchMore(const QModelIndex& parent) const -> bool override;
  auto fetchMore(const QModelIndex& parent) -> void override;

  [[nodiscard]] auto query() const -> QString { return query_; }
  auto query(const QString& text) -> void;
  [[nodiscard]] auto order() const -> QString;
  auto order(const QString& name) -> void;
  [[nodiscard]] auto show_audio() const -> bool { return show_audio_; }
  auto show_audio(bool show) -> void;
  [[nodiscard]] auto show_video() const -> bool { return show_video_; }
  auto show_video(bool show) -> void;
  [[nodiscard]] auto show_playlists() const -> bool { return show_playlists_; }
  auto show_playlists(bool show) -> void;
  [[nodiscard]] auto active() const -> bool;
  [[nodiscard]] auto match_count() const -> int;

  ///
  /// The shortest query that searches.
  ///
  /// \return The length, in UTF-16 code units, as QString counts them.
  ///
  [[nodiscard]] static constexpr auto min_query_length() -> int { return 3; }

signals:
  void query_changed();
  void order_changed();
  void filter_changed();
  void match_count_changed();

private:
  enum class sort_order : std::uint8_t
  {
    name,
    date_added
  };

  // Recomputes the matches and resets the list to its first batch.
  auto refresh() -> void;
  // Whether an entry is of a kind shown, and contains needle.
  [[nodiscard]] auto accepts(const media_entry& entry, const QString& needle) const -> bool;
  auto filter(bool& flag, bool show) -> void;

  std::span<const media_entry> catalogue_;
  QString query_;
  sort_order order_ = sort_order::name;
  bool show_audio_ = true;
  bool show_video_ = true;
  bool show_playlists_ = true;
  std::vector<std::size_t> matches_; // Indices into catalogue_, in display order.
  std::size_t loaded_ = 0;           // How many of matches_ are rows so far.
};

} // namespace amps
