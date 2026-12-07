///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "amps_gui.hpp"
#include "catalogue_search.hpp"
#include "dummy_catalogue.hpp"
#include "dummy_player.hpp"
#include "playlist_model.hpp"
#include "search_model.hpp"

#include <QCoreApplication>
#include <QGuiApplication>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QString>
#include <QTimer>
#include <QVariant>
#include <QVariantMap>

#include <chrono>
#include <cstddef>
#include <memory>
#include <optional>

namespace amps
{

///
///
amps_gui::amps_gui() = default;

///
///
amps_gui::~amps_gui() = default;

///
///
auto amps_gui::run(const int argc, char** argv, const std::optional<std::chrono::milliseconds> quit_after) -> int
{
  argc_ = argc;
  app_ = std::make_unique<QGuiApplication>(argc_, argv);
  static constexpr auto catalogue_size = std::size_t{5000};
  catalogue_ = make_dummy_catalogue(catalogue_size);
  playlist_ = std::make_unique<playlist_model>(catalogue_);
  search_backend_ = std::make_unique<catalogue_search>(catalogue_);
  search_ = std::make_unique<search_model>(*search_backend_);
  player_ = std::make_unique<dummy_player>(*playlist_);
  engine_ = std::make_unique<QQmlApplicationEngine>();
  engine_->setInitialProperties(
    QVariantMap{
      {  QStringLiteral("search_model"),   QVariant::fromValue(search_.get())},
      {QStringLiteral("playlist_model"), QVariant::fromValue(playlist_.get())},
      {        QStringLiteral("player"),   QVariant::fromValue(player_.get())},
  });

  QObject::connect(
    engine_.get(),
    &QQmlApplicationEngine::objectCreationFailed,
    app_.get(),
    [] -> void { QCoreApplication::exit(1); },
    Qt::QueuedConnection);
  engine_->loadFromModule("Amps", "Main");
  if(quit_after)
  {
    QTimer::singleShot(*quit_after, app_.get(), &QCoreApplication::quit);
  }

  return QGuiApplication::exec();
}

} // namespace amps
