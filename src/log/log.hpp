#pragma once

#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"

namespace logs {

    void setup();

    inline std::shared_ptr<spdlog::logger> console = nullptr;

    template <typename... Args>
    void LOG(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        if (console) {
            console->info(fmt, std::forward<Args>(args)...);
        }
    }

    template <typename... Args>
    void WARN(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        if (console) {
            console->warn(fmt, std::forward<Args>(args)...);
        }
    }

    template <typename... Args>
    void ERR(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        if (console) {
            console->error(fmt, std::forward<Args>(args)...);
        }
    }

}