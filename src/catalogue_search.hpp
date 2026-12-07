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
#include "search_backend.hpp"
#include "search_request.hpp"

#include <QString>
#include <QStringMatcher>
#include <QtTypes>

#include <cstddef>
#include <optional>
#include <span>
#include <stop_token>
#include <string>
#include <vector>

namespace amps
{

///
/// A search_backend over a catalogue held in memory, which is what the dummy
/// library is.
///
/// The first call builds an index, on the worker thread the model calls from:
/// every title, artist and album case-folded once, into one buffer, and every
/// entry's place in either order, collated once with QCollator. A search then
/// converts and folds nothing but the needle, and sorts by integers.
///
/// It also keeps what it found last. A request that differs from the last one
/// only in its order or its kinds sorts or filters those matches again without
/// looking at any text, and a text that contains the last one, as it does
/// while the user types on, searches only the last one's matches.
///
class catalogue_search final : public search_backend
{
public:
  ///
  /// Builds nothing yet; the index is built on the first call.
  ///
  /// \param catalogue The library to search. Kept, not copied, so it must
  ///                  outlive this object and must not change under it.
  ///
  explicit catalogue_search(std::span<const media_entry> catalogue);

  /// \copydoc search_backend::count
  [[nodiscard]] auto count(const search_request& request, const std::stop_token& stop) -> std::size_t override;
  /// \copydoc search_backend::rows
  [[nodiscard]] auto
  rows(const search_request& request, std::size_t offset, std::size_t limit, const std::stop_token& stop)
    -> std::vector<media_entry> override;

private:
  // Builds the index, if it has not been built.
  auto build() -> void;
  // Makes matches_ the matches of request. False if stopped first, with the
  // matches of the request before left in place.
  [[nodiscard]] auto search(const search_request& request, const std::stop_token& stop) -> bool;
  // Finds the entries whose text contains text, among candidates, or among
  // every entry where candidates is null. None if stopped first.
  [[nodiscard]] auto
  find(const std::string& text, const std::vector<std::size_t>* candidates, const std::stop_token& stop) const
    -> std::optional<std::vector<std::size_t>>;
  // Whether an entry's title, artist or album contains what needle matches.
  [[nodiscard]] auto contains(std::size_t entry, const QStringMatcher& needle) const -> bool;

  std::span<const media_entry> catalogue_;

  // The index, which build() fills.
  bool built_ = false;
  QString folded_;                     // Every entry's title, artist and album, case-folded, apart by U+0000.
  std::vector<qsizetype> starts_;      // Where each entry's text starts in folded_, and one past the last.
  std::vector<std::size_t> name_rank_; // Each entry's place in name order.
  std::vector<std::size_t> date_rank_; // Each entry's place in date order.

  // What the last search found.
  std::optional<std::string> text_;       // The last text searched for; none before the first.
  std::vector<std::size_t> text_matches_; // The entries containing text_, in catalogue order.
  std::optional<search_request> request_; // The last request; none before the first.
  std::vector<std::size_t> matches_;      // The entries matching request_, in its order.
};

} // namespace amps
