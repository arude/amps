///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "media_roles.hpp"
#include "media_entry.hpp"

#include <QByteArray>
#include <QDate>
#include <QHash>
#include <QString>
#include <QtTypes>
#include <QVariant>
#include <QVariantMap>

#include <chrono>
#include <utility>

namespace
{

///
/// The day as a QDate.
///
/// QDate has a constructor from std::chrono::year_month_day, but Qt declares
/// it only where the library claims all of C++20's <chrono> through
/// __cpp_lib_chrono. libc++ does not, for want of the time zone database, so
/// on macOS the constructor is missing; this builds the date from its parts.
///
/// \param day The day.
/// \return The same day.
///
auto to_qdate(const std::chrono::sys_days day) -> QDate
{
  const auto date = std::chrono::year_month_day{day};
  return QDate{
    static_cast<int>(date.year()),
    static_cast<int>(static_cast<unsigned>(date.month())),
    static_cast<int>(static_cast<unsigned>(date.day()))};
}

} // namespace

namespace amps
{

///
///
auto media_role_names() -> QHash<int, QByteArray>
{
  return {
    {  std::to_underlying(media_role::entry_id),   "entry_id"},
    {     std::to_underlying(media_role::title),      "title"},
    {    std::to_underlying(media_role::artist),     "artist"},
    {     std::to_underlying(media_role::album),      "album"},
    {      std::to_underlying(media_role::kind),       "kind"},
    {std::to_underlying(media_role::date_added), "date_added"},
    {  std::to_underlying(media_role::duration),   "duration"},
    {   std::to_underlying(media_role::art_hue),    "art_hue"},
  };
}

///
///
auto media_data(const media_entry& entry, const int role) -> QVariant
{
  switch(static_cast<media_role>(role))
  {
  case media_role::entry_id: return QVariant::fromValue(static_cast<qulonglong>(entry.id));
  case media_role::title: return QString::fromStdString(entry.title);
  case media_role::artist: return QString::fromStdString(entry.artist);
  case media_role::album: return QString::fromStdString(entry.album);
  case media_role::kind: return media_kind_name(entry.kind);
  case media_role::date_added: return to_qdate(entry.date_added);
  case media_role::duration: return QVariant::fromValue(static_cast<qlonglong>(entry.duration.count()));
  case media_role::art_hue: return entry.art_hue;
  }
  return {};
}

///
///
auto media_map(const media_entry& entry) -> QVariantMap
{
  auto map = QVariantMap{};
  const auto names = media_role_names();
  for(const auto& [role, name] : names.asKeyValueRange())
  {
    map.insert(QString::fromUtf8(name), media_data(entry, role));
  }
  return map;
}

///
///
auto media_kind_name(const media_kind kind) -> QString
{
  switch(kind)
  {
  case media_kind::audio: return QStringLiteral("audio");
  case media_kind::video: return QStringLiteral("video");
  case media_kind::playlist: return QStringLiteral("playlist");
  }
  return {};
}

} // namespace amps
