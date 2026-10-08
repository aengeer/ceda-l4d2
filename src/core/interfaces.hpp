#pragma once
#include "../context.hpp"

namespace interfaces {
    void setup();

    template <typename Interface>
    Interface* Capture(const char* moduleName, const char* interfaceName) noexcept;

    inline IBaseClientDLL* client = nullptr;
    inline IClientEntityList* entityList = nullptr;
    inline IClientModeShared* clientMode = nullptr;
    inline IEngineTrace* engineTrace = nullptr;
    inline IEngineVGui* engineVGui = nullptr;
    inline IGlobalVars* globals = nullptr;
    inline IGlowManager* glow = nullptr;
    inline IMaterialSystem* materialSystem = nullptr;
    inline IStudioRender* studioRender = nullptr;
    inline ISurface* surface = nullptr;
    inline IVDebugOverlay* debugOverlay = nullptr;
    inline IVEngineClient* engine = nullptr;
    inline IVModelInfo* modelInfo = nullptr;
    inline IVPanel* panel = nullptr;

    inline void* keyValuesSystem = nullptr;

}