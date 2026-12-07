///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "search_model.hpp"
#include "media_entry.hpp"
#include "media_roles.hpp"
#include "search_backend.hpp"
#include "search_request.hpp"

#include "arude/exception_report.hpp"
#include "arude/log.hpp"

#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QMetaObject>
#include <QModelIndex>
#include <QString>
#include <QVariant>

#include <Qt>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <optional>
#include <ranges>
#include <stop_token>
#include <utility>
#include <vector>

namespace amps
{

///
///
search_model::search_model(search_backend& backend)
  : backend_{&backend}
{ worker_.setMaxThreadCount(1); }

///
///
search_model::~search_model()
{
  // The worker's work calls the backend and posts to this object, so it has
  // to be over before either may go. Stopped first, so it ends soon.
  stop_.request_stop();
  worker_.waitForDone();
}

///
///
auto search_model::rowCount(const QModelIndex& parent) const -> int
{ return parent.isValid() ? 0 : static_cast<int>(rows_.size()); }

///
///
auto search_model::data(const QModelIndex& index, const int role) const -> QVariant
{
  if(!index.isValid() || std::cmp_less(index.row(), 0) || std::cmp_greater_equal(index.row(), rows_.size()))
  {
    return {};
  }
  return media_data(rows_[static_cast<std::size_t>(index.row())], role);
}

///
///
auto search_model::roleNames() const -> QHash<int, QByteArray>
{ return media_role_names(); }

///
///
auto search_model::canFetchMore(const QModelIndex& parent) const -> bool
{ return !parent.isValid() && !searching_ && !fetching_ && rows_.size() < match_count_.value_or(0); }

///
///
auto search_model::fetchMore(const QModelIndex& parent) -> void
{
  // Matches remain only for a search, so request_ holds one past canFetchMore().
  if(!request_ || !canFetchMore(parent))
  {
    return;
  }
  fetching_ = true;
  run(
    [backend = backend_, request = *request_, offset = rows_.size()](const std::stop_token& stop)
      -> std::vector<media_entry> { return backend->rows(request, offset, batch_size, stop); },
    [this](std::vector<media_entry> rows) -> void { fetched(std::move(rows)); });
}

///
///
auto search_model::query(const QString& text) -> void
{
  if(text == query_)
  {
    return;
  }
  query_ = text;
  emit query_changed();
  update();
}

///
///
auto search_model::order() const -> QString
{ return order_ == search_order::name ? QStringLiteral("name") : QStringLiteral("date_added"); }

///
///
auto search_model::order(const QString& name) -> void
{
  const auto wanted = name == QStringLiteral("date_added") ? search_order::date_added : search_order::name;
  if(wanted == order_)
  {
    return;
  }
  order_ = wanted;
  emit order_changed();
  update();
}

///
///
auto search_model::show_audio(const bool show) -> void
{ filter(show_audio_, show); }

///
///
auto search_model::show_video(const bool show) -> void
{ filter(show_video_, show); }

///
///
auto search_model::show_playlists(const bool show) -> void
{ filter(show_playlists_, show); }

///
///
auto search_model::active() const -> bool
{ return query_.trimmed().size() >= min_query_length(); }

///
///
auto search_model::match_count() const -> int
{ return match_count_ ? static_cast<int>(*match_count_) : -1; }

///
///
auto search_model::request() const -> std::optional<search_request>
{
  if(!active())
  {
    return std::nullopt;
  }
  return search_request{
    .text = query_.trimmed().toCaseFolded().toStdString(),
    .order = order_,
    .audio = show_audio_,
    .video = show_video_,
    .playlists = show_playlists_,
  };
}

///
///
auto search_model::update() -> void
{
  auto next = request();
  if(next == request_)
  {
    return;
  }
  stop_.request_stop();
  stop_ = std::stop_source{};
  fetching_ = false;
  const auto was_active = request_.has_value();
  request_ = next;

  if(!next)
  {
    if(!rows_.empty())
    {
      beginResetModel();
      rows_.clear();
      endResetModel();
    }
    match_count(0);
    searching(false);
    return;
  }

  if(!was_active)
  {
    match_count(std::nullopt);
  }
  searching(true);
  run(
    [backend = backend_, request = *std::move(next)](const std::stop_token& stop) -> first_batch
    {
      const auto count = backend->count(request, stop);
      return {.match_count = count, .rows = backend->rows(request, 0, batch_size, stop)};
    },
    [this](first_batch batch) -> void { searched(std::move(batch)); });
}

///
///
auto search_model::searched(first_batch batch) -> void
{
  if(std::ranges::equal(rows_, batch.rows, {}, &media_entry::id, &media_entry::id))
  {
    // The same entries as before: keep the view's rows, its scroll position
    // and its selection, which a reset would lose.
    rows_ = std::move(batch.rows);
    if(!rows_.empty())
    {
      emit dataChanged(index(0), index(static_cast<int>(rows_.size()) - 1));
    }
  }
  else
  {
    beginResetModel();
    rows_ = std::move(batch.rows);
    endResetModel();
  }
  match_count(batch.match_count);
  searching(false);
}

///
///
auto search_model::fetched(std::vector<media_entry> rows) -> void
{
  fetching_ = false;
  if(!rows.empty())
  {
    const auto first = static_cast<int>(rows_.size());
    beginInsertRows({}, first, first + static_cast<int>(rows.size()) - 1);
    std::ranges::move(rows, std::back_inserter(rows_));
    endInsertRows();
  }
  // A short batch is the last, whatever the count said: the library may have
  // changed between the two calls, and asking again would bring nothing.
  if(rows.size() < batch_size)
  {
    match_count(rows_.size());
  }
}

///
///
auto search_model::searching(const bool value) -> void
{
  if(value == searching_)
  {
    return;
  }
  searching_ = value;
  emit searching_changed();
}

///
///
auto search_model::match_count(const std::optional<std::size_t> count) -> void
{
  if(count == match_count_)
  {
    return;
  }
  match_count_ = count;
  emit match_count_changed();
}

///
///
auto search_model::filter(bool& flag, const bool show) -> void
{
  if(flag == show)
  {
    return;
  }
  flag = show;
  emit filter_changed();
  update();
}

///
///
auto search_model::run(auto work, auto done) -> void
{
  worker_.start(
    [this, stop = stop_.get_token(), work = std::move(work), done = std::move(done)] mutable -> void
    {
      // Replaced while it waited for the worker.
      if(stop.stop_requested())
      {
        return;
      }
      auto result = decltype(work(stop)){};
      try
      {
        result = work(stop);
      }
      catch(...)
      {
        // Shown as nothing found, or no more rows, rather than left searching.
        ARUDE_LOGE("amps", "The search failed: {}", arude::exception_report());
      }
      // Checked again here, on this object's thread, since it is only there
      // that a replacement happens.
      QMetaObject::invokeMethod(
        this,
        [stop, done = std::move(done), result = std::move(result)] mutable -> void
        {
          if(!stop.stop_requested())
          {
            done(std::move(result));
          }
        },
        Qt::QueuedConnection);
    });
}

} // namespace amps
