///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// amps is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
/// amps.com, the console launcher for amps.exe on Windows. Built for Windows
/// only.
///
/// amps.exe is a GUI-subsystem program, so that starting it from the Start
/// menu or Explorer opens no console window beside the Qt window. The price is
/// that cmd and PowerShell neither wait for a GUI program nor give it their
/// console: run from a console, amps would return to the prompt at once and
/// print --help and --version after it, if at all, with its exit code lost.
///
/// amps.com is a console program that starts amps.exe with its own standard
/// handles, waits for it and returns its exit code. It sits beside amps.exe,
/// and cmd and PowerShell take .com before .exe when both are on the PATH, so
/// typing amps in a console runs it.
///
#include "arude/exception.hpp"
#include "arude/exception_report.hpp"

#include <windows.h>

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <format>
#include <memory>
#include <print>
#include <string>
#include <string_view>
#include <system_error>

namespace
{

///
/// Closes a Windows handle; the deleter of handle_t.
///
struct handle_closer
{
  ///
  /// Closes handle.
  ///
  /// \param handle Handle to close, never null.
  ///
  auto operator()(HANDLE handle) const -> void;
};

///
///
auto handle_closer::operator()(const HANDLE handle) const -> void
{ CloseHandle(handle); }

/// A Windows handle that is closed with its owner.
using handle_t = std::unique_ptr<void, handle_closer>;

///
/// Returns the message Windows has for the calling thread's last error.
///
[[nodiscard]] auto last_error_message() -> std::string
{ return std::system_category().message(static_cast<int>(GetLastError())); }

///
/// Returns the full path of this executable.
///
/// \throws arude::exception If Windows cannot say.
///
[[nodiscard]] auto own_path() -> std::filesystem::path
{
  // MAX_PATH is only a first guess: Windows truncates a longer path to fit,
  // and says so by filling the buffer entirely.
  auto buffer = std::wstring(MAX_PATH, L'\0');
  while(true)
  {
    const auto length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
    if(length == 0)
    {
      throw arude::exception{std::format("amps: cannot find amps.com's own path: {}", last_error_message())};
    }
    if(length < buffer.size())
    {
      buffer.resize(length);
      return buffer;
    }
    buffer.resize(buffer.size() * 2);
  }
}

///
/// Returns this process's command line after the program name, unchanged, so
/// that amps.exe parses exactly the arguments amps.com was given.
/// The program name ends at the first space or tab outside double quotes,
/// as the C runtime parses it; no backslash escapes apply within it.
///
[[nodiscard]] auto arguments() -> std::wstring_view
{
  const auto line = std::wstring_view{GetCommandLineW()};
  auto quoted = false;
  const auto end = std::ranges::find_if(
    line,
    [&quoted](const wchar_t c)
    {
      if(c == L'"')
      {
        quoted = !quoted;
      }
      return !quoted && (c == L' ' || c == L'\t');
    });
  return {end, line.end()};
}

///
/// Returns one of this process's standard handles, made inheritable so that
/// amps.exe can be given it, or null where this process has none.
///
/// \param id STD_INPUT_HANDLE, STD_OUTPUT_HANDLE or STD_ERROR_HANDLE.
///
[[nodiscard]] auto inheritable_std_handle(const DWORD id) -> HANDLE
{
  const auto handle = GetStdHandle(id);
  if(
    handle == nullptr ||
    handle == INVALID_HANDLE_VALUE ||
    SetHandleInformation(handle, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT) == FALSE)
  {
    return nullptr;
  }
  return handle;
}

///
/// Runs amps.exe from beside this executable with this process's arguments
/// and standard handles, and waits for it to end.
///
/// \return The exit code of amps.exe.
/// \throws arude::exception If amps.exe cannot be started.
///
[[nodiscard]] auto run_amps() -> int
{
  auto amps = own_path();
  amps.replace_extension(L".exe");

  // A path cannot contain a double quote, so quoting it needs no escapes.
  auto command_line = std::format(L"\"{}\"{}", amps.native(), arguments());

  auto startup = STARTUPINFOW{};
  startup.cb = static_cast<DWORD>(sizeof(startup));
  startup.dwFlags = STARTF_USESTDHANDLES;
  startup.hStdInput = inheritable_std_handle(STD_INPUT_HANDLE);
  startup.hStdOutput = inheritable_std_handle(STD_OUTPUT_HANDLE);
  startup.hStdError = inheritable_std_handle(STD_ERROR_HANDLE);

  auto process = PROCESS_INFORMATION{};
  if(
    CreateProcessW(
      amps.c_str(), command_line.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &startup, &process) == FALSE)
  {
    throw arude::exception{std::format("amps: cannot start {}: {}", amps.string(), last_error_message())};
  }
  const auto process_handle = handle_t{process.hProcess};
  const auto thread_handle = handle_t{process.hThread};

  // From here on amps.com lives through Ctrl+C and Ctrl+Break, so it can still
  // return amps.exe's exit code. amps.exe shares amps.com's console, receives
  // the same event, and quits on it as a console program would. A handler
  // routine rather than ignoring the events outright, which amps.exe would
  // inherit.
  SetConsoleCtrlHandler(
    [](const DWORD event) -> BOOL { return event == CTRL_C_EVENT || event == CTRL_BREAK_EVENT ? TRUE : FALSE; }, TRUE);

  WaitForSingleObject(process_handle.get(), INFINITE);
  auto exit_code = DWORD{1};
  GetExitCodeProcess(process_handle.get(), &exit_code);
  return static_cast<int>(exit_code);
}

} // namespace

///
/// Runs amps.exe, the program amps.com launches.
///
/// \return What amps.exe returns, or 1 when it cannot be started, with the
///         reason on stderr.
///
auto main() -> int
{
  try
  {
    return run_amps();
  }
  catch(...)
  {
    // The report is built and printed inside a try of its own, so that a
    // failure there still leaves a line on stderr rather than terminating.
    try
    {
      std::println(stderr, "{}", arude::exception_report());
    }
    catch(...)
    {
      std::fputs("amps: failed to report an exception.\n", stderr);
    }
    return 1;
  }
}
