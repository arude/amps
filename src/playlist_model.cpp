///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "playlist_model.hpp"
#include "media_entry.hpp"
#include "media_roles.hpp"

#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QModelIndex>
#include <QtTypes>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

#include <algorithm>
#include <cstddef>
#include <ranges>
#include <span>
#include <vector>

namespace
{

///
/// The dummy playlist to start with: every 37th single entry, a spread of
/// audio and video. No playlists, which a real playlist would expand into
/// their items.
///
auto initial_entries(const std::span<const amps::media_entry> catalogue) -> std::vector<amps::media_entry>
{
  static constexpr auto stride = std::size_t{37};
  static constexpr auto initial_count = std::size_t{24};
  // Picked by index rather than with std::views::stride, which Apple's libc++
  // does not have yet.
  const auto picks = (catalogue.size() + stride - 1) / stride;
  return std::views::iota(std::size_t{0}, picks) |
         std::views::transform(
           [catalogue](const std::size_t i) -> const amps::media_entry& { return catalogue[i * stride]; }) |
         std::views::filter(
           [](const amps::media_entry& entry) -> bool { return entry.kind != amps::media_kind::playlist; }) |
         std::views::take(initial_count) |
         std::ranges::to<std::vector>();
}

} // namespace

namespace amps
{

///
///
playlist_model::playlist_model(const std::span<const media_entry> catalogue)
  : catalogue_{catalogue}
  , entries_{initial_entries(catalogue)}
  , current_{entries_.empty() ? -1 : 0}
{
}

///
///
auto playlist_model::rowCount(const QModelIndex& parent) const -> int
{ return parent.isValid() ? 0 : count(); }

///
///
auto playlist_model::data(const QModelIndex& index, const int role) const -> QVariant
{
  if(!index.isValid() || index.row() < 0 || index.row() >= count())
  {
    return {};
  }
  return media_data(entries_.at(static_cast<std::size_t>(index.row())), role);
}

///
///
auto playlist_model::roleNames() const -> QHash<int, QByteArray>
{ return media_role_names(); }

///
///
auto playlist_model::current_index(const int row) -> void
{
  if(row == current_ || row < -1 || row >= count())
  {
    return;
  }
  current_ = row;
  emit current_changed();
  emit upcoming_changed();
}

///
///
auto playlist_model::count() const -> int
{ return static_cast<int>(entries_.size()); }

///
///
auto playlist_model::total_duration() const -> qlonglong
{
  return std::ranges::fold_left(
    entries_,
    qlonglong{0},
    [](const qlonglong sum, const media_entry& entry) -> qlonglong
    { return sum + static_cast<qlonglong>(entry.duration.count()); });
}

///
///
auto playlist_model::current() const -> QVariantMap
{ return current_ < 0 ? QVariantMap{} : media_map(entries_.at(static_cast<std::size_t>(current_))); }

///
///
auto playlist_model::upcoming() const -> QVariantList
{
  auto list = QVariantList{};
  for(const auto& entry : entries_ | std::views::drop(current_ + 1) | std::views::take(upcoming_count))
  {
    list.append(media_map(entry));
  }
  return list;
}

///
///
bool playlist_model::append(const qulonglong entry_id) // NOLINT(modernize-use-trailing-return-type): moc.
{
  const auto found = std::ranges::find(catalogue_, entry_id, &media_entry::id);
  if(found == catalogue_.end())
  {
    return false;
  }
  beginInsertRows({}, count(), count());
  entries_.push_back(*found);
  endInsertRows();
  emit count_changed();
  if(current_ < 0)
  {
    current_index(0);
  }
  else if(count() - current_ - 1 <= upcoming_count)
  {
    emit upcoming_changed();
  }
  return true;
}

///
///
bool playlist_model::next(const bool wrap) // NOLINT(modernize-use-trailing-return-type): moc.
{
  if(current_ + 1 < count())
  {
    current_index(current_ + 1);
    return true;
  }
  if(wrap && count() > 0)
  {
    current_index(0);
    return current_ == 0;
  }
  return false;
}

///
///
bool playlist_model::previous() // NOLINT(modernize-use-trailing-return-type): moc.
{
  if(current_ <= 0)
  {
    return false;
  }
  current_index(current_ - 1);
  return true;
}

} // namespace amps
