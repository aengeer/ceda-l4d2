#include "../context.hpp"

#include "log.hpp"

#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/spdlog.h"

void logs::setup() {
  if (AllocConsole()) {
    freopen_s((FILE **)stdout, "CONOUT$", "w", stdout);
    freopen_s((FILE **)stderr, "CONOUT$", "w", stderr);

    std::ios::sync_with_stdio(true);
  }
  console = spdlog::stdout_color_mt("console");
  spdlog::set_default_logger(console);

  console->set_level(spdlog::level::info);
}
