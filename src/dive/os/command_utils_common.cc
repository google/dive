/*
Copyright 2026 Google Inc.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

#include <string>
#include <string_view>

#include "absl/log/absl_log.h"
#include "dive/os/command_utils.h"

namespace Dive
{

std::string AdbSession::AdbCommandEscape(absl::Span<const std::string_view> args)
{
    std::string command;
    for (auto arg : args)
    {
        if (!command.empty())
        {
            command.append(" ");
        }
        command.append(PlatformArgumentEscape(arg));
    }
    return command;
}

std::string AdbSession::AdbShellString(absl::Span<const std::string_view> args)
{
    std::string command;
    for (auto arg : args)
    {
        if (!command.empty())
        {
            command.append(" ");
        }
        command.append(PosixShellArgumentEscape(arg));
    }
    return command;
}

// Note: not the most readable way of commandline escaping :(

std::string PosixShellArgumentEscape(std::string_view original)
{
    std::string escaped;
    escaped.reserve(original.size() + 2);  // this is a guess
    escaped.push_back('\'');
    for (char c : original)
    {
        if (c == '\0')
        {
            ABSL_LOG(FATAL) << "NUL in shell string";
        }
        if (c == '\'')
        {
            escaped.append("'\\''");
            continue;
        }
        escaped.push_back(c);
    }
    escaped.push_back('\'');
    return escaped;
}

std::string WindowsCrtArgumentEscape(std::string_view original)
{
    std::string escaped;
    escaped.reserve(original.size() + 2);  // this is a guess
    escaped.push_back('"');
    size_t back_slash_count = 0;
    for (char c : original)
    {
        if (c == '\0')
        {
            ABSL_LOG(FATAL) << "NUL in shell string";
        }
        if (c == '"')
        {
            escaped.append(back_slash_count + 1, '\\');
        }
        back_slash_count = (c == '\\' ? back_slash_count + 1 : 0);
        escaped.push_back(c);
    }
    escaped.append(back_slash_count, '\\');
    escaped.push_back('"');
    return escaped;
}

}  // namespace Dive
