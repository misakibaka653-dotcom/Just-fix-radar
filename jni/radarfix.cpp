#include <mod/amlmod.h>
#include <mod/logger.h>

MYMODCFG(net.user.radarfix, GTASA Radar Fix, 1.0, user)

static void* hGTASA = nullptr;
static void (*LoadTextures)() = nullptr;
static void (*DrawMap_o)() = nullptr;
static bool done = false;
static int frames = 0;

static void* FindSym(const char* const* names) {
    for (int i = 0; names[i]; ++i) {
        void* p = aml->GetSym(hGTASA, names[i]);
        if (p) { logger->Info("RadarFix: found %s", names[i]); return p; }
    }
    return nullptr;
}

static void DrawMap_hook() {
    if (!done && ++frames >= 300) {
        done = true;
        if (LoadTextures) {
            LoadTextures();
            logger->Info("RadarFix: radar textures reloaded");
        }
    }
    DrawMap_o();
}

extern "C" void OnModLoad() {
    logger->SetTag("RadarFix");
    hGTASA = aml->GetLibHandle("libGTASA.so");
    if (!hGTASA) { logger->Error("libGTASA.so not found"); return; }

    static const char* loadNames[] = {
        "_ZN6CRadar12LoadTexturesEv", "_ZN6CRadar11LoadTextureEv", nullptr };
    static const char* drawNames[] = {
        "_ZN6CRadar7DrawMapEv", "_ZN6CRadar12DrawRadarMapEv", "_ZN6CRadar4DrawEv", nullptr };

    LoadTextures = (void(*)())FindSym(loadNames);
    void* draw = FindSym(drawNames);

    if (!LoadTextures || !draw) {
        logger->Error("RadarFix: symbols missing, plugin idle (see logcat)");
        return;
    }
    aml->Hook(draw, (void*)DrawMap_hook, (void**)&DrawMap_o);
}
