///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
#include "amps_gui.hpp"

#include <QCoreApplication>
#include <QGuiApplication>
#include <QObject>
#include <QQmlApplicationEngine>

#include <memory>

namespace arude
{

///
///
amps_gui::amps_gui() = default;

///
///
amps_gui::~amps_gui() = default;

///
///
auto amps_gui::run(const int argc, char** argv) -> int
{
  argc_ = argc;
  app_ = std::make_unique<QGuiApplication>(argc_, argv);
  engine_ = std::make_unique<QQmlApplicationEngine>();

  QObject::connect(
    engine_.get(),
    &QQmlApplicationEngine::objectCreationFailed,
    app_.get(),
    [] -> void { QCoreApplication::exit(1); },
    Qt::QueuedConnection);
  engine_->loadFromModule("Amps", "Main");

  return QGuiApplication::exec();
}

} // namespace arude
