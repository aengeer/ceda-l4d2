#pragma once

#include "../context.hpp"

class IClientEntity;
class IBaseClientDLL;
class IClientEntityList;
class IClientModeShared;
class IEngineTrace;
class IEngineVGui;
class IGlobalVars;
class IGlowManager;
class IMaterialSystem;
class IStudioRender;
class ISurface;
class IVDebugOverlay;
class IVEngineClient;
class IVModelInfo;
class IVPanel;

#include "../sdk/interfaces/ibaseclientdll.hpp"
#include "../sdk/interfaces/icliententitylist.hpp"
#include "../sdk/interfaces/iclientmodeshared.hpp"
#include "../sdk/interfaces/ienginetrace.hpp"
#include "../sdk/interfaces/ienginevgui.hpp"
#include "../sdk/interfaces/iglobalvars.hpp"
#include "../sdk/interfaces/iglowmanager.hpp"
#include "../sdk/interfaces/imaterialsystem.hpp"
#include "../sdk/interfaces/istudiorender.hpp"
#include "../sdk/interfaces/isurface.hpp"
#include "../sdk/interfaces/ivengineview.hpp"
#include "../sdk/interfaces/ivdebugoverlay.hpp"
#include "../sdk/interfaces/ivengineclient.hpp"
#include "../sdk/interfaces/ivmodelinfo.hpp"
#include "../sdk/interfaces/ivpanel.hpp"

namespace interfaces {
    void setup();

    template <typename Interface>
    Interface* Capture(const char* moduleName, const char* interfaceName);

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
    inline IVEngineView* engineView = nullptr;
    inline IVDebugOverlay* debugOverlay = nullptr;
    inline IVEngineClient* engine = nullptr;
    inline IVModelInfo* modelInfo = nullptr;
    inline IVPanel* panel = nullptr;

    // third-party
    inline IDirect3DDevice9* pDevice = nullptr;

}