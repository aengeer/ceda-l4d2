#include "memory.hpp"

#include <cstdint>
#include <vector>

void memoryhandle::Setup() noexcept {
  uint8_t* allocKeyValuesEngine = PatternScan("engine.dll", "? ? ? ? ? ? ? ?");
  uint8_t* allocKeyValuesClient = nullptr;
  uint8_t* insertIntoTree = nullptr;

  uint8_t* keyValuesFromString = nullptr;
  uint8_t* glowManager = nullptr;
}
uint8_t memoryhandle::PatternScan(const char* moduleName, const char* pattern) noexcept {
  static auto PatternToByte = [](const char* pattern) noexcept -> const std::vector<int> {

  }
}