#ifndef LOG_H
#define LOG_H

#include <cstdio>
#include <string>
#include <string_view>

namespace logging
{
    enum class Severity
    {
        Debug,
        Info,
        Warning,
        Error,
        None
    };

    constexpr Severity ACTIVE_LEVEL {Severity::Warning};

    constexpr std::string_view label(Severity level)
    {
        switch (level)
        {
            case Severity::Debug:
                return {"DEBUG"};
            case Severity::Info:
                return {"INFO "};
            case Severity::Warning:
                return {"WARN "};
            case Severity::Error:
                return {"ERROR"};
            default:
                return {"NONE "};
        }
    }

    template <Severity Level, typename... Args>
    void log(std::string_view format, Args... args)
    {
        if constexpr (Level >= ACTIVE_LEVEL)
        {
            const std::string_view name {label(Level)};
            std::printf("[C++ %.*s] ", static_cast<int>(name.size()), name.data());

            const std::string text {format};
            std::printf(text.c_str(), args...);
            std::printf("\n");
        }
    }
}

#endif
