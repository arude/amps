///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///

#include "catalogue_search.hpp"
#include "dummy_catalogue.hpp"
#include "media_entry.hpp"
#include "media_roles.hpp"
#include "search_backend.hpp"
#include "search_model.hpp"
#include "search_request.hpp"

#include "arude/exception.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QAbstractItemModel>
#include <QCoreApplication>
#include <QEventLoop>
#include <QMetaObject>
#include <QObject>
#include <QString>
#include <QTimer>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stop_token>
#include <thread>
#include <utility>
#include <vector>

namespace
{

// Runs the event loop until done() holds, or five seconds have gone.
auto wait_until(const std::function<bool()>& done) -> bool
{
  static constexpr auto patience = std::chrono::seconds{5};
  auto timeout = QTimer{};
  timeout.setSingleShot(true);
  timeout.start(patience);
  while(!done() && timeout.isActive())
  {
    QCoreApplication::processEvents(QEventLoop::WaitForMoreEvents);
  }
  return done();
}

auto wait_for_search(const amps::search_model& model) -> bool
{
  return wait_until([&model] -> bool { return !model.searching(); });
}

// The ids of the rows the model has loaded.
auto ids(const amps::search_model& model) -> std::vector<std::uint64_t>
{
  auto result = std::vector<std::uint64_t>{};
  for(auto row = 0; row < model.rowCount({}); ++row)
  {
    const auto id = model.data(model.index(row), static_cast<int>(amps::media_role::entry_id));
    result.push_back(id.toULongLong());
  }
  return result;
}

// The ids of every match of a request, from a backend that has seen nothing before.
auto expected_ids(const std::vector<amps::media_entry>& catalogue, const amps::search_request& request)
  -> std::vector<std::uint64_t>
{
  auto search = amps::catalogue_search{catalogue};
  auto result = std::vector<std::uint64_t>{};
  for(const auto& entry : search.rows(request, 0, std::numeric_limits<std::size_t>::max(), {}))
  {
    result.push_back(entry.id);
  }
  return result;
}

// The first batch of expected_ids().
auto first_batch(std::vector<std::uint64_t> all) -> std::vector<std::uint64_t>
{
  all.resize(std::min(all.size(), amps::search_model::batch_size));
  return all;
}

// Counts the model's resets.
class reset_counter final
{
public:
  explicit reset_counter(const amps::search_model& model)
    : connection_{QObject::connect(&model, &QAbstractItemModel::modelReset, [this] -> void { ++count_; })}
  {
  }
  ~reset_counter() { QObject::disconnect(connection_); }
  reset_counter(const reset_counter&) = delete;
  reset_counter(reset_counter&&) = delete;
  auto operator=(const reset_counter&) -> reset_counter& = delete;
  auto operator=(reset_counter&&) -> reset_counter& = delete;

  [[nodiscard]] auto count() const -> int { return count_; }

private:
  int count_ = 0;
  QMetaObject::Connection connection_;
};

// A catalogue_search that counts the calls it has finished, which the test
// thread can watch without running the event loop.
class counting_backend final : public amps::search_backend
{
public:
  explicit counting_backend(const std::span<const amps::media_entry> catalogue)
    : search_{catalogue}
  {
  }

  [[nodiscard]] auto count(const amps::search_request& request, const std::stop_token& stop) -> std::size_t override
  {
    const auto result = search_.count(request, stop);
    ++finished_;
    return result;
  }

  [[nodiscard]] auto rows(
    const amps::search_request& request, const std::size_t offset, const std::size_t limit, const std::stop_token& stop)
    -> std::vector<amps::media_entry> override
  {
    auto result = search_.rows(request, offset, limit, stop);
    ++finished_;
    return result;
  }

  [[nodiscard]] auto finished() const -> int { return finished_; }

private:
  amps::catalogue_search search_;
  std::atomic<int> finished_ = 0;
};

// A backend whose every call fails, as a database might.
class failing_backend final : public amps::search_backend
{
public:
  failing_backend() = default;

  [[nodiscard]] auto
  count([[maybe_unused]] const amps::search_request& request, [[maybe_unused]] const std::stop_token& stop)
    -> std::size_t override
  { throw arude::exception{"The library is gone."}; }

  [[nodiscard]] auto rows(
    [[maybe_unused]] const amps::search_request& request,
    [[maybe_unused]] const std::size_t offset,
    [[maybe_unused]] const std::size_t limit,
    [[maybe_unused]] const std::stop_token& stop) -> std::vector<amps::media_entry> override
  { throw arude::exception{"The library is gone."}; }
};

} // namespace

TEST_CASE("search_model searches from the third character on")
{
  const auto catalogue = amps::make_dummy_catalogue(2000);
  auto backend = amps::catalogue_search{catalogue};
  auto model = amps::search_model{backend};

  model.query("mi");
  CHECK_FALSE(model.active());
  CHECK_FALSE(model.searching());
  CHECK(model.match_count() == 0);
  CHECK(model.rowCount({}) == 0);

  model.query("Mid");
  CHECK(model.active());
  CHECK(model.searching());
  CHECK(model.match_count() == -1); // Not known yet.
  CHECK(model.rowCount({}) == 0);

  REQUIRE(wait_for_search(model));
  const auto expected = expected_ids(catalogue, {.text = "mid"});
  REQUIRE(expected.size() > amps::search_model::batch_size);
  CHECK(std::cmp_equal(model.match_count(), expected.size()));
  CHECK(ids(model) == first_batch(expected));
}

TEST_CASE("search_model loads the rest of the matches a batch at a time")
{
  const auto catalogue = amps::make_dummy_catalogue(2000);
  auto backend = amps::catalogue_search{catalogue};
  auto model = amps::search_model{backend};
  model.query("the");
  REQUIRE(wait_for_search(model));

  while(model.canFetchMore({}))
  {
    const auto rows = model.rowCount({});
    model.fetchMore({});
    // One batch at a time: the view asks again once this one is in.
    CHECK_FALSE(model.canFetchMore({}));
    REQUIRE(wait_until([&model, rows] -> bool { return model.rowCount({}) > rows; }));
  }

  CHECK(model.rowCount({}) == model.match_count());
  CHECK(ids(model) == expected_ids(catalogue, {.text = "the"}));
}

TEST_CASE("search_model does nothing for a change that changes nothing")
{
  const auto catalogue = amps::make_dummy_catalogue(2000);
  auto backend = amps::catalogue_search{catalogue};
  auto model = amps::search_model{backend};
  model.query("mid");
  REQUIRE(wait_for_search(model));
  const auto resets = reset_counter{model};

  model.query("mid ");
  model.query(" MID");
  CHECK_FALSE(model.searching());
  model.order("name");
  model.show_audio(true);
  CHECK_FALSE(model.searching());
  CHECK(resets.count() == 0);

  // Too short clears the list, once; too short again leaves it be.
  model.query("mi");
  model.query("m");
  model.query("");
  CHECK_FALSE(model.searching());
  CHECK(model.rowCount({}) == 0);
  CHECK(resets.count() == 1);
}

TEST_CASE("search_model keeps the rows when a search finds the same ones")
{
  const auto catalogue = amps::make_dummy_catalogue(2000);
  auto backend = amps::catalogue_search{catalogue};
  auto model = amps::search_model{backend};
  model.query("midn");
  REQUIRE(wait_for_search(model));
  const auto before = ids(model);
  const auto resets = reset_counter{model};

  // Every title with "midn" in it has "midnight".
  model.query("midnight");
  REQUIRE(wait_for_search(model));

  CHECK(resets.count() == 0);
  CHECK(ids(model) == before);
}

TEST_CASE("search_model shows only the last of changes made faster than it searches")
{
  const auto catalogue = amps::make_dummy_catalogue(20000);
  auto backend = amps::catalogue_search{catalogue};
  auto model = amps::search_model{backend};
  const auto resets = reset_counter{model};

  model.query("mid");
  model.query("midn");
  model.order("date_added");
  model.query("harb");
  model.show_video(false);
  REQUIRE(wait_for_search(model));

  const auto expected =
    expected_ids(catalogue, {.text = "harb", .order = amps::search_order::date_added, .video = false});
  CHECK(std::cmp_equal(model.match_count(), expected.size()));
  CHECK(ids(model) == first_batch(expected));
  // The searches before were dropped, not shown on the way.
  CHECK(resets.count() == 1);
}

TEST_CASE("search_model drops the results of a search replaced after it finished")
{
  const auto catalogue = amps::make_dummy_catalogue(2000);
  auto backend = counting_backend{catalogue};
  auto model = amps::search_model{backend};
  const auto resets = reset_counter{model};

  // Its count and its first batch done, and its results on their way back
  // through the event loop, which has not run yet.
  model.query("mid");
  while(backend.finished() < 2)
  {
    std::this_thread::yield();
  }
  model.query("harb");
  REQUIRE(wait_for_search(model));

  CHECK(ids(model) == first_batch(expected_ids(catalogue, {.text = "harb"})));
  CHECK(resets.count() == 1);
}

TEST_CASE("search_model keeps the count before until a later search has its own")
{
  const auto catalogue = amps::make_dummy_catalogue(2000);
  auto backend = amps::catalogue_search{catalogue};
  auto model = amps::search_model{backend};
  model.query("mid");
  REQUIRE(wait_for_search(model));
  const auto before = model.match_count();

  model.query("midnight h");
  CHECK(model.searching());
  CHECK(model.match_count() == before);

  REQUIRE(wait_for_search(model));
  CHECK(std::cmp_equal(model.match_count(), expected_ids(catalogue, {.text = "midnight h"}).size()));
}

TEST_CASE("search_model shows nothing found when the backend fails")
{
  auto backend = failing_backend{};
  auto model = amps::search_model{backend};

  model.query("mid");
  REQUIRE(wait_for_search(model));

  CHECK(model.match_count() == 0);
  CHECK(model.rowCount({}) == 0);
  CHECK_FALSE(model.canFetchMore({}));
}

TEST_CASE("search_model can be destroyed while it searches")
{
  const auto catalogue = amps::make_dummy_catalogue(200000);
  auto backend = amps::catalogue_search{catalogue};
  {
    auto model = amps::search_model{backend};
    model.query("mid");
    CHECK(model.searching());
  }
  // The worker is done with the backend: it can be used from here.
  CHECK(backend.count({.text = "mid"}, {}) > 0);
}
