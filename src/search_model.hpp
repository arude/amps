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
#include "search_request.hpp"

#include "arude/non_owning_t.hpp"

#include <QtQmlIntegration/qqmlintegration.h>
#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QThreadPool>
#include <QVariant>

#include <cstddef>
#include <optional>
#include <stop_token>
#include <vector>

namespace amps
{

// Only taken by reference and kept by pointer; the full type is in search_backend.hpp.
class search_backend;

} // namespace amps

namespace amps
{

///
/// The search list: the library entries matching a query, filtered by kind and
/// sorted by name or by date added.
///
/// A query shorter than min_query_length() matches nothing, so the list stays
/// empty until the third character.
///
/// The GUI thread only ever asks: the search_backend does the work, on a
/// worker thread of the model's own, and the list changes once it is done. A
/// search asks the backend for the number of matches and for the first
/// batch_size of them; the view then grows the list a batch at a time as it
/// scrolls, through canFetchMore() and fetchMore(), each batch a call of its
/// own. The model never holds more matches than the view has loaded.
///
/// A change that does not change the search, such as a trailing space or one
/// short query replacing another, does nothing. A change that does stops the
/// work for the search before, which may still be running, and discards its
/// results. Until the new results are in, the list goes on showing the old.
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
  /// Whether a search is running, whose results the list does not show yet.
  Q_PROPERTY(bool searching READ searching NOTIFY searching_changed)
  /// The number of matches, of which rowCount() may so far show fewer, or -1
  /// while not known; see match_count().
  Q_PROPERTY(int match_count READ match_count NOTIFY match_count_changed)
  /// The shortest query that searches; see min_query_length().
  Q_PROPERTY(int min_query_length READ min_query_length CONSTANT)

public:
  /// Rows the first search loads, and that each fetchMore() adds after it.
  static constexpr auto batch_size = std::size_t{50};

  ///
  /// Starts with an empty query, sorted by name, showing every kind.
  ///
  /// \param backend Where the matches come from. Kept, not copied, so it must
  ///                outlive the model. Called on the model's worker thread
  ///                only, and from nowhere else while the model lives.
  ///
  explicit search_model(search_backend& backend);
  /// Stops the search running, if any, and waits for the worker to finish it.
  ~search_model() override;
  search_model(const search_model&) = delete;
  search_model(search_model&&) = delete;
  auto operator=(const search_model&) -> search_model& = delete;
  auto operator=(search_model&&) -> search_model& = delete;

  /// The number of matches loaded as rows so far; 0 for a child of a row.
  [[nodiscard]] auto rowCount(const QModelIndex& parent) const -> int override;
  /// A field of a loaded match, by media_role; see media_data().
  [[nodiscard]] auto data(const QModelIndex& index, int role) const -> QVariant override;
  /// The names of the media roles; see media_role_names().
  [[nodiscard]] auto roleNames() const -> QHash<int, QByteArray> override;
  ///
  /// Whether matches remain that are not rows yet, and can be asked for now.
  ///
  /// \return False while a search or a batch is under way: the view asks
  ///         again once the rows it brings are in and it reaches their end.
  ///
  [[nodiscard]] auto canFetchMore(const QModelIndex& parent) const -> bool override;
  /// Asks the backend for up to batch_size more matches, added at the end once they are in.
  auto fetchMore(const QModelIndex& parent) -> void override;

  /// The query, as set.
  [[nodiscard]] auto query() const -> QString { return query_; }
  ///
  /// Sets the query, and searches again unless that changes nothing: ignoring
  /// surrounding white space and case, or both before and after too short.
  ///
  /// \param text The query.
  ///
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
  /// Whether a search is running, whose results the list does not show yet.
  [[nodiscard]] auto searching() const -> bool { return searching_; }
  ///
  /// The number of matches of the search the list shows, loaded or not.
  ///
  /// \return The count; 0 while the query is too short; and -1 once it is
  ///         long enough, until the first search is done. A later search
  ///         leaves the count before in place until its own is in.
  ///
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
  /// A search started, or its results came in.
  void searching_changed();
  /// The number of matches changed.
  void match_count_changed();

private:
  // What the first call for a search brings back.
  struct first_batch
  {
    std::size_t match_count = 0;
    std::vector<media_entry> rows;
  };

  // The search the query, the order and the kinds make; none while the query
  // is too short.
  [[nodiscard]] auto request() const -> std::optional<search_request>;
  // Starts the search request() makes, unless it is the one already made.
  auto update() -> void;
  // Shows a search's results, which the worker found.
  auto searched(first_batch batch) -> void;
  // Adds a batch of rows, which the worker read.
  auto fetched(std::vector<media_entry> rows) -> void;
  auto searching(bool value) -> void;
  auto match_count(std::optional<std::size_t> count) -> void;
  auto filter(bool& flag, bool show) -> void;
  // Runs work on the worker, and hands what it returns to done back on this
  // object's thread, unless the search it belongs to has been replaced by then.
  auto run(auto work, auto done) -> void;

  arude::non_owning_t<search_backend> backend_;
  QString query_;
  search_order order_ = search_order::name;
  bool show_audio_ = true;
  bool show_video_ = true;
  bool show_playlists_ = true;
  std::optional<search_request> request_;      // The search the list shows, or is about to.
  std::stop_source stop_;                      // Stops the work for request_ once it is replaced.
  std::vector<media_entry> rows_;              // The matches loaded so far, in order.
  std::optional<std::size_t> match_count_ = 0; // None while not known.
  bool searching_ = false;                     // Whether the first batch of request_ is under way.
  bool fetching_ = false;                      // Whether a further batch is.
  QThreadPool worker_;                         // One thread, so the backend is never called twice at once.
};

} // namespace amps
