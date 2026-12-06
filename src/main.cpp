#include "main.hpp"
#include "mod.hpp"

MYMODCFGNAME(DeviceBlack.BikeFlipFix, BikeFlipFix, 2.1, DeviceBlack, BikeFlipFix)

namespace Main {

uintptr_t g_libGTASA = 0;
ModConfig g_modConfig;

static void LoadConfig() {
    g_modConfig.maxRotationSpeed = cfg->Bind("MaxRotationSpeed", 0.002f)->GetFloat();
    g_modConfig.phase1Multiplier = cfg->Bind("Phase1Multiplier", 1.0f)->GetFloat();
    g_modConfig.phase2Multiplier = cfg->Bind("Phase2Multiplier", 0.3f)->GetFloat();
    g_modConfig.phase3Multiplier = cfg->Bind("Phase3Multiplier", 0.5f)->GetFloat();
    g_modConfig.rotationTransitionTime = cfg->Bind("RotationTransitionTime", 0.18f)->GetFloat();
    g_modConfig.pitchInputSign = cfg->Bind("PitchInputSign", -1.0f)->GetFloat();
    g_modConfig.inputDeadzone = cfg->Bind("InputDeadzone", 0.06f)->GetFloat();

    if (g_modConfig.maxRotationSpeed < 0.0f) g_modConfig.maxRotationSpeed = 0.0f;
    if (g_modConfig.phase1Multiplier < 0.0f) g_modConfig.phase1Multiplier = 0.0f;
    if (g_modConfig.phase2Multiplier < 0.0f) g_modConfig.phase2Multiplier = 0.0f;
    if (g_modConfig.phase3Multiplier < 0.0f) g_modConfig.phase3Multiplier = 0.0f;
    if (g_modConfig.rotationTransitionTime < 0.0f) g_modConfig.rotationTransitionTime = 0.0f;
    if (g_modConfig.inputDeadzone < 0.0f) g_modConfig.inputDeadzone = 0.0f;
    if (g_modConfig.inputDeadzone > 0.95f) g_modConfig.inputDeadzone = 0.95f;
    if (g_modConfig.pitchInputSign == 0.0f) g_modConfig.pitchInputSign = -1.0f;

    logger->Info("BikeFlipFix config: max=%.5f phases=%.2f/%.2f/%.2f sign=%.1f deadzone=%.2f",
        g_modConfig.maxRotationSpeed,
        g_modConfig.phase1Multiplier,
        g_modConfig.phase2Multiplier,
        g_modConfig.phase3Multiplier,
        g_modConfig.pitchInputSign,
        g_modConfig.inputDeadzone);
}

ON_MOD_LOAD() {
    g_libGTASA = aml->GetLib("libGTASA.so");
    if (!g_libGTASA) {
        logger->Error("Failed to load the game library!");
        return;
    }
    LoadConfig();
    Mod::Setup();
}

} // namespace Main
