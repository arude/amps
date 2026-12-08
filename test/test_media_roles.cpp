///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "media_entry.hpp"
#include "media_roles.hpp"
#include "test/test_catalogue.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QByteArray>
#include <QDate>
#include <QString>
#include <QtTypes>
#include <QVariant>

#include <chrono>
#include <utility>

namespace
{

// An entry's data for role.
auto data(const amps::media_entry& entry, const amps::media_role role) -> QVariant
{ return amps::media_data(entry, std::to_underlying(role)); }

// The date the date_added role gives for an entry added on day.
auto date_of(const std::chrono::sys_days day) -> QDate
{
  auto entry = amps::test::entry(1, "Day");
  entry.date_added = day;
  return data(entry, amps::media_role::date_added).toDate();
}

} // namespace

TEST_CASE("media_role_names names every role")
{
  const auto names = amps::media_role_names();
  CHECK(names.size() == 8);
  CHECK(names.value(std::to_underlying(amps::media_role::entry_id)) == QByteArray{"entry_id"});
  CHECK(names.value(std::to_underlying(amps::media_role::title)) == QByteArray{"title"});
  CHECK(names.value(std::to_underlying(amps::media_role::artist)) == QByteArray{"artist"});
  CHECK(names.value(std::to_underlying(amps::media_role::album)) == QByteArray{"album"});
  CHECK(names.value(std::to_underlying(amps::media_role::kind)) == QByteArray{"kind"});
  CHECK(names.value(std::to_underlying(amps::media_role::date_added)) == QByteArray{"date_added"});
  CHECK(names.value(std::to_underlying(amps::media_role::duration)) == QByteArray{"duration"});
  CHECK(names.value(std::to_underlying(amps::media_role::art_hue)) == QByteArray{"art_hue"});
}

TEST_CASE("media_data gives each role its part of the entry")
{
  auto entry = amps::test::entry(42, "Northern Lights", "Halvorsen", "Field Notes", amps::media_kind::video, 14);
  entry.duration = std::chrono::seconds{245};
  entry.art_hue = 210;

  CHECK(data(entry, amps::media_role::entry_id).value<qulonglong>() == 42);
  CHECK(data(entry, amps::media_role::title).toString() == QStringLiteral("Northern Lights"));
  CHECK(data(entry, amps::media_role::artist).toString() == QStringLiteral("Halvorsen"));
  CHECK(data(entry, amps::media_role::album).toString() == QStringLiteral("Field Notes"));
  CHECK(data(entry, amps::media_role::kind).toString() == QStringLiteral("video"));
  CHECK(data(entry, amps::media_role::date_added).toDate() == QDate(2026, 12, 14));
  CHECK(data(entry, amps::media_role::duration).value<qlonglong>() == 245);
  CHECK(data(entry, amps::media_role::art_hue).toInt() == 210);
}

TEST_CASE("media_data gives the day an entry was added across the calendar")
{
  // QDate is built from the day's parts, which a leap day, the Unix epoch, the
  // day before it and the end of a year would show up if they slipped.
  using std::chrono::year;
  CHECK(date_of(std::chrono::sys_days{year{2024} / 2 / 29}) == QDate(2024, 2, 29));
  CHECK(date_of(std::chrono::sys_days{year{1970} / 1 / 1}) == QDate(1970, 1, 1));
  CHECK(date_of(std::chrono::sys_days{year{1969} / 12 / 31}) == QDate(1969, 12, 31));
  CHECK(date_of(std::chrono::sys_days{year{2026} / 12 / 31}) == QDate(2026, 12, 31));
}

TEST_CASE("media_data gives nothing for a role it does not know")
{
  const auto entry = amps::test::entry(1, "Song");
  CHECK_FALSE(amps::media_data(entry, Qt::DisplayRole).isValid());
  CHECK_FALSE(amps::media_data(entry, std::to_underlying(amps::media_role::art_hue) + 1).isValid());
}

TEST_CASE("media_map holds every role's data under the role's name")
{
  const auto entry = amps::test::entry(7, "Road Trip", "Various", "Mixes", amps::media_kind::playlist);
  const auto map = amps::media_map(entry);
  const auto names = amps::media_role_names();
  CHECK(map.size() == names.size());
  for(const auto& [role, name] : names.asKeyValueRange())
  {
    CHECK(map.value(QString::fromUtf8(name)) == amps::media_data(entry, role));
  }
}

TEST_CASE("media_kind_name names every kind")
{
  CHECK(amps::media_kind_name(amps::media_kind::audio) == QStringLiteral("audio"));
  CHECK(amps::media_kind_name(amps::media_kind::video) == QStringLiteral("video"));
  CHECK(amps::media_kind_name(amps::media_kind::playlist) == QStringLiteral("playlist"));
}
