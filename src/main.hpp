#pragma once

#include <cinttypes>
#include <cmath>

#include <mod/amlmod.h>
#include <mod/config.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/plugin.h>

namespace Main {

struct ModConfig {
    float maxRotationSpeed;
    float phase1Multiplier;
    float phase2Multiplier;
    float phase3Multiplier;
    float rotationTransitionTime;
    float pitchInputSign;
    float inputDeadzone;
};

extern uintptr_t g_libGTASA;
extern ModConfig g_modConfig;

} // namespace Main
