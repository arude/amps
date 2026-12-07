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
  /// Whether audio entries are shown.
  Q_PROPERTY(bool show_audio READ show_audio WRITE show_audio NOTIFY filter_changed)
  /// Whether video entries are shown.
  Q_PROPERTY(bool show_video READ show_video WRITE show_video NOTIFY filter_changed)
  /// Whether playlists are shown.
  Q_PROPERTY(bool show_playlists READ show_playlists WRITE show_playlists NOTIFY filter_changed)
  /// Whether the query is long enough to search with.
  Q_PROPERTY(bool active READ active NOTIFY query_changed)
  /// The number of matches, of which rowCount() may so far show fewer.
  Q_PROPERTY(int match_count READ match_count NOTIFY match_count_changed)
  /// The shortest query that searches; see min_query_length().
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

  /// The number of matches loaded as rows so far; 0 for a child of a row.
  [[nodiscard]] auto rowCount(const QModelIndex& parent) const -> int override;
  /// A field of a loaded match, by media_role; see media_data().
  [[nodiscard]] auto data(const QModelIndex& index, int role) const -> QVariant override;
  /// The names of the media roles; see media_role_names().
  [[nodiscard]] auto roleNames() const -> QHash<int, QByteArray> override;
  /// Whether matches remain that are not rows yet.
  [[nodiscard]] auto canFetchMore(const QModelIndex& parent) const -> bool override;
  /// Loads up to batch_size more matches as rows, at the end.
  auto fetchMore(const QModelIndex& parent) -> void override;

  /// The query, as set.
  [[nodiscard]] auto query() const -> QString { return query_; }
  /// Sets the query and searches again. Surrounding white space is ignored.
  auto query(const QString& text) -> void;
  /// The sort order, "name" or "date_added".
  [[nodiscard]] auto order() const -> QString;
  /// Sets the sort order, "name" or "date_added"; anything else means "name".
  auto order(const QString& name) -> void;
  /// Whether audio entries are shown.
  [[nodiscard]] auto show_audio() const -> bool { return show_audio_; }
  /// Shows or hides audio entries.
  auto show_audio(bool show) -> void;
  /// Whether video entries are shown.
  [[nodiscard]] auto show_video() const -> bool { return show_video_; }
  /// Shows or hides video entries.
  auto show_video(bool show) -> void;
  /// Whether playlists are shown.
  [[nodiscard]] auto show_playlists() const -> bool { return show_playlists_; }
  /// Shows or hides playlists.
  auto show_playlists(bool show) -> void;
  /// Whether the query, trimmed, is at least min_query_length() long.
  [[nodiscard]] auto active() const -> bool;
  /// The number of matches, loaded or not.
  [[nodiscard]] auto match_count() const -> int;

  ///
  /// The shortest query that searches.
  ///
  /// \return The length, in UTF-16 code units, as QString counts them.
  ///
  [[nodiscard]] static constexpr auto min_query_length() -> int { return 3; }

signals:
  /// The query changed, and with it perhaps active.
  void query_changed();
  /// The sort order changed.
  void order_changed();
  /// One of the kinds was shown or hidden.
  void filter_changed();
  /// The number of matches may have changed.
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
