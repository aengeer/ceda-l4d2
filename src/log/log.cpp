#include "../context.hpp"

#include "log.hpp"

#include "spdlog/sinks/ansicolor_sink-inl.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/wincolor_sink.h"

#include "spdlog/spdlog.h"

void logs::setup() {
    if (AllocConsole()) {
        HANDLE hConOut = CreateFileA("CONOUT$",
                                     GENERIC_READ | GENERIC_WRITE,
                                     FILE_SHARE_READ | FILE_SHARE_WRITE,
                                     nullptr,
                                     OPEN_EXISTING,
                                     FILE_ATTRIBUTE_NORMAL,
                                     nullptr);
        if (hConOut != INVALID_HANDLE_VALUE) {
            SetStdHandle(STD_OUTPUT_HANDLE, hConOut);
            SetStdHandle(STD_ERROR_HANDLE, hConOut);

            DWORD dwMode = 0;
            if (GetConsoleMode(hConOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hConOut, dwMode);
            }
        }
        auto sink =
            std::make_shared<spdlog::sinks::wincolor_stdout_sink_mt>(spdlog::color_mode::always);

        console = std::make_shared<spdlog::logger>("console", sink);

        spdlog::set_default_logger(console);
        console->set_level(spdlog::level::info);
        console->flush_on(spdlog::level::info);
    }
}