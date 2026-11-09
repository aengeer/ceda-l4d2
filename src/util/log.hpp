#pragma once

#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"

namespace logs {

    void setup();

    inline std::shared_ptr<spdlog::logger> console = nullptr;

    template <typename... Args>
    void LOG(Args&&... args) {
        console->info(std::forward<Args>(args)...);
    }

}