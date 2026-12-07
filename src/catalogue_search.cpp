///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "catalogue_search.hpp"
#include "media_entry.hpp"
#include "search_request.hpp"

#include <QChar>
#include <QCollator>
#include <QCollatorSortKey>
#include <QString>
#include <QStringMatcher>
#include <QStringView>
#include <QtTypes>

#include <Qt>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <functional>
#include <optional>
#include <ranges>
#include <span>
#include <stop_token>
#include <string>
#include <utility>
#include <vector>

namespace
{

// Entries a search looks at between two checks of its stop token: enough that
// checking costs nothing, few enough that a stop takes well under a millisecond.
inline constexpr auto stop_check_interval = std::size_t{4096};

// Separates the fields in the folded buffer, so that a needle cannot match
// across two of them. Nothing typed into the search box contains it.
inline constexpr auto separator = QChar{u'\0'};

// Each entry's place in an order.
auto ranks(const std::span<const std::size_t> order) -> std::vector<std::size_t>
{
  auto result = std::vector<std::size_t>(order.size());
  for(auto place = std::size_t{0}; place < order.size(); ++place)
  {
    result[order[place]] = place;
  }
  return result;
}

} // namespace

namespace amps
{

///
///
catalogue_search::catalogue_search(const std::span<const media_entry> catalogue)
  : catalogue_{catalogue}
{
}

///
///
auto catalogue_search::count(const search_request& request, const std::stop_token& stop) -> std::size_t
{ return search(request, stop) ? matches_.size() : 0; }

///
///
auto catalogue_search::rows(
  const search_request& request, const std::size_t offset, const std::size_t limit, const std::stop_token& stop)
  -> std::vector<media_entry>
{
  if(!search(request, stop))
  {
    return {};
  }
  return matches_ |
         std::views::drop(offset) |
         std::views::take(limit) |
         std::views::transform([this](const std::size_t entry) -> media_entry { return catalogue_[entry]; }) |
         std::ranges::to<std::vector>();
}

///
///
auto catalogue_search::build() -> void
{
  if(built_)
  {
    return;
  }

  auto length = qsizetype{0};
  for(const auto& entry : catalogue_)
  {
    length += static_cast<qsizetype>(entry.title.size() + entry.artist.size() + entry.album.size() + 2);
  }
  folded_.reserve(length);
  starts_.reserve(catalogue_.size() + 1);
  for(const auto& entry : catalogue_)
  {
    starts_.push_back(folded_.size());
    folded_ += QString::fromStdString(entry.title).toCaseFolded();
    folded_ += separator;
    folded_ += QString::fromStdString(entry.artist).toCaseFolded();
    folded_ += separator;
    folded_ += QString::fromStdString(entry.album).toCaseFolded();
  }
  starts_.push_back(folded_.size());

  // Sort keys turn each comparison into a byte compare, where QCollator::compare()
  // would collate both titles afresh every time.
  auto collator = QCollator{};
  collator.setCaseSensitivity(Qt::CaseInsensitive);
  const auto keys = catalogue_ |
                    std::views::transform(
                      [&collator](const media_entry& entry) -> QCollatorSortKey
                      { return collator.sortKey(QString::fromStdString(entry.title)); }) |
                    std::ranges::to<std::vector>();
  auto order = std::views::iota(std::size_t{0}, catalogue_.size()) | std::ranges::to<std::vector>();
  std::ranges::sort(
    order,
    [&keys](const std::size_t lhs, const std::size_t rhs) -> bool
    {
      const auto result = keys[lhs].compare(keys[rhs]);
      return result != 0 ? result < 0 : lhs < rhs;
    });
  name_rank_ = ranks(order);

  // Stable, so that entries added on the same day stay in name order. The
  // dates are copied out first, where they lie close together.
  const auto dates = catalogue_ | std::views::transform(&media_entry::date_added) | std::ranges::to<std::vector>();
  std::ranges::stable_sort(
    order, std::ranges::greater{}, [&dates](const std::size_t entry) -> std::chrono::sys_days { return dates[entry]; });
  date_rank_ = ranks(order);

  built_ = true;
}

///
///
auto catalogue_search::search(const search_request& request, const std::stop_token& stop) -> bool
{
  if(request_ == request)
  {
    return true;
  }
  build();

  if(text_ != request.text)
  {
    // Whatever contains the new text also contains any part of it, so a text
    // that extends the last one need only look at the last one's matches.
    const auto narrows = text_.has_value() && request.text.contains(*text_);
    auto found = find(request.text, narrows ? &text_matches_ : nullptr, stop);
    if(!found)
    {
      return false;
    }
    text_ = request.text;
    text_matches_ = *std::move(found);
  }

  const auto& rank = request.order == search_order::name ? name_rank_ : date_rank_;
  auto matches =
    text_matches_ |
    std::views::filter(
      [this, &request](const std::size_t entry) -> bool { return request.shows(catalogue_[entry].kind); }) |
    std::ranges::to<std::vector>();
  std::ranges::sort(matches, {}, [&rank](const std::size_t entry) -> std::size_t { return rank[entry]; });
  request_ = request;
  matches_ = std::move(matches);
  return true;
}

///
///
auto catalogue_search::find(
  const std::string& text, const std::vector<std::size_t>* const candidates, const std::stop_token& stop) const
  -> std::optional<std::vector<std::size_t>>
{
  auto found = std::vector<std::size_t>{};
  const auto needle = QString::fromStdString(text);
  // A needle with the separator in it would match across fields.
  if(needle.contains(separator))
  {
    return found;
  }
  const auto matcher = QStringMatcher{needle};
  const auto count = candidates != nullptr ? candidates->size() : catalogue_.size();
  for(auto i = std::size_t{0}; i < count; ++i)
  {
    if(i % stop_check_interval == 0 && stop.stop_requested())
    {
      return std::nullopt;
    }
    const auto entry = candidates != nullptr ? (*candidates)[i] : i;
    if(contains(entry, matcher))
    {
      found.push_back(entry);
    }
  }
  return found;
}

///
///
auto catalogue_search::contains(const std::size_t entry, const QStringMatcher& needle) const -> bool
{
  const auto start = starts_[entry];
  return needle.indexIn(QStringView{folded_}.sliced(start, starts_[entry + 1] - start)) != -1;
}

} // namespace amps
