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

#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QModelIndex>
#include <QString>
#include <QVariant>

#include <Qt>

#include <algorithm>
#include <cstddef>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

namespace amps
{

///
///
search_model::search_model(const std::span<const media_entry> catalogue)
  : catalogue_{catalogue}
{
}

///
///
auto search_model::rowCount(const QModelIndex& parent) const -> int
{ return parent.isValid() ? 0 : static_cast<int>(loaded_); }

///
///
auto search_model::data(const QModelIndex& index, const int role) const -> QVariant
{
  if(!index.isValid() || std::cmp_less(index.row(), 0) || std::cmp_greater_equal(index.row(), loaded_))
  {
    return {};
  }
  return media_data(catalogue_[matches_.at(static_cast<std::size_t>(index.row()))], role);
}

///
///
auto search_model::roleNames() const -> QHash<int, QByteArray>
{ return media_role_names(); }

///
///
auto search_model::canFetchMore(const QModelIndex& parent) const -> bool
{ return !parent.isValid() && loaded_ < matches_.size(); }

///
///
auto search_model::fetchMore(const QModelIndex& parent) -> void
{
  if(!canFetchMore(parent))
  {
    return;
  }
  const auto count = std::min(batch_size, matches_.size() - loaded_);
  beginInsertRows({}, static_cast<int>(loaded_), static_cast<int>(loaded_ + count - 1));
  loaded_ += count;
  endInsertRows();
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
  refresh();
}

///
///
auto search_model::order() const -> QString
{ return order_ == sort_order::name ? QStringLiteral("name") : QStringLiteral("date_added"); }

///
///
auto search_model::order(const QString& name) -> void
{
  const auto wanted = name == QStringLiteral("date_added") ? sort_order::date_added : sort_order::name;
  if(wanted == order_)
  {
    return;
  }
  order_ = wanted;
  emit order_changed();
  refresh();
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
{ return static_cast<int>(matches_.size()); }

///
///
auto search_model::refresh() -> void
{
  beginResetModel();
  matches_.clear();
  loaded_ = 0;
  if(active())
  {
    const auto needle = query_.trimmed();
    matches_ =
      std::views::iota(std::size_t{0}, catalogue_.size()) |
      std::views::filter([this, &needle](const std::size_t i) -> bool { return accepts(catalogue_[i], needle); }) |
      std::ranges::to<std::vector>();

    const auto by_name = [this](const std::size_t lhs, const std::size_t rhs) -> bool
    {
      const auto order = QString::compare(
        QString::fromStdString(catalogue_[lhs].title),
        QString::fromStdString(catalogue_[rhs].title),
        Qt::CaseInsensitive);
      return order != 0 ? order < 0 : lhs < rhs;
    };
    const auto by_date = [this, &by_name](const std::size_t lhs, const std::size_t rhs) -> bool
    {
      const auto& left = catalogue_[lhs].date_added;
      const auto& right = catalogue_[rhs].date_added;
      return left != right ? left > right : by_name(lhs, rhs);
    };
    if(order_ == sort_order::name)
    {
      std::ranges::sort(matches_, by_name);
    }
    else
    {
      std::ranges::sort(matches_, by_date);
    }
    loaded_ = std::min(batch_size, matches_.size());
  }
  endResetModel();
  emit match_count_changed();
}

///
///
auto search_model::accepts(const media_entry& entry, const QString& needle) const -> bool
{
  const auto shown = (entry.kind == media_kind::audio && show_audio_) ||
                     (entry.kind == media_kind::video && show_video_) ||
                     (entry.kind == media_kind::playlist && show_playlists_);
  if(!shown)
  {
    return false;
  }
  return QString::fromStdString(entry.title).contains(needle, Qt::CaseInsensitive) ||
         QString::fromStdString(entry.artist).contains(needle, Qt::CaseInsensitive) ||
         QString::fromStdString(entry.album).contains(needle, Qt::CaseInsensitive);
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
  refresh();
}

} // namespace amps
