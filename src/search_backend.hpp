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

#include <cstddef>
#include <stop_token>
#include <vector>

namespace amps
{

///
/// Where search_model gets its matches: the library, searched in memory by
/// catalogue_search for now, and in a database later.
///
/// The model asks for the number of matches and for the rows apart, a page at
/// a time, as a database answers a COUNT query and a LIMIT/OFFSET query apart.
/// It never holds every match, so a backend need not compute them all, only
/// count them and produce the page asked for.
///
/// Both are called on a worker thread, never two at once and never on the GUI
/// thread, so they may block. Either may also be called for a request that has
/// already been replaced, since the user types faster than a search finishes.
/// A long search therefore checks its stop token now and then, and once a stop
/// has been requested it returns early, with any value: the model discards the
/// result of a stopped call unseen.
///
class search_backend
{
public:
  /// Deletes through the base are allowed, so an owner may pick a backend at run time.
  virtual ~search_backend() = default;
  search_backend(const search_backend&) = delete;
  search_backend(search_backend&&) = delete;
  auto operator=(const search_backend&) -> search_backend& = delete;
  auto operator=(search_backend&&) -> search_backend& = delete;

  ///
  /// Counts the entries matching a request.
  ///
  /// \param request What to match.
  /// \param stop Requested once the result is no longer wanted.
  /// \return The number of matches. Meaningless once a stop has been requested.
  /// \throws Whatever the backend fails with. The model logs it and shows no
  ///         matches.
  ///
  [[nodiscard]] virtual auto count(const search_request& request, const std::stop_token& stop) -> std::size_t = 0;

  ///
  /// Reads a page of the entries matching a request, in the request's order.
  ///
  /// \param request What to match.
  /// \param offset How many matches to skip.
  /// \param limit The most to return.
  /// \param stop Requested once the result is no longer wanted.
  /// \return Up to limit entries, fewer at the end of the matches. Meaningless
  ///         once a stop has been requested.
  /// \throws Whatever the backend fails with. The model logs it and loads no
  ///         more rows.
  ///
  [[nodiscard]] virtual auto
  rows(const search_request& request, std::size_t offset, std::size_t limit, const std::stop_token& stop)
    -> std::vector<media_entry> = 0;

protected:
  search_backend() = default;
};

} // namespace amps
