///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
/// The model roles a media_entry is shown to QML under, and the functions that
/// convert one for QML.
///
#pragma once

#include "media_entry.hpp"

#include <QByteArray>
#include <QHash>
#include <QString>
#include <QVariant>
#include <QVariantMap>

#include <Qt>

namespace amps
{

///
/// The roles search_model and playlist_model share, so that an addon's item
/// delegate reads the same names from either list. QML sees them under the
/// names media_role_names() gives, which match the enumerators.
///
enum class media_role : int // NOLINT(performance-enum-size): Qt passes roles as int.
{
  entry_id = Qt::UserRole + 1,
  title,
  artist,
  album,
  kind,
  date_added,
  duration,
  art_hue
};

///
/// The role names for QAbstractItemModel::roleNames().
///
/// \return One name per media_role, keyed by its value.
///
[[nodiscard]] auto media_role_names() -> QHash<int, QByteArray>;

///
/// One field of an entry, for QAbstractItemModel::data().
///
/// \param entry Entry to read.
/// \param role A media_role, as an int.
/// \return The field, or an invalid QVariant for a role that is not a media_role.
///         date_added is a QDate, duration whole seconds, kind its name.
///
[[nodiscard]] auto media_data(const media_entry& entry, int role) -> QVariant;

///
/// Every field of an entry, under the same names as the roles, for properties
/// such as playlist_model::current that hand QML a single entry.
///
/// \param entry Entry to convert.
/// \return The fields, as media_data() gives them.
///
[[nodiscard]] auto media_map(const media_entry& entry) -> QVariantMap;

///
/// The name QML sees for a kind: "audio", "video" or "playlist".
///
/// \param kind Kind to name.
/// \return Its name.
///
[[nodiscard]] auto media_kind_name(media_kind kind) -> QString;

} // namespace amps
