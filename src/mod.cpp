#include "mod.hpp"
#include "main.hpp"

#include <algorithm>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/base/Matrix.h>
#include <aml-psdk/game_sa/base/Timer.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>
#include <aml-psdk/game_sa/entity/Vehicle.h>

namespace Mod {

class CPad;
static CPad* (*CPad_GetPad)(int) = nullptr;
static int (*CPad_GetSteeringUpDown)(void*) = nullptr;

static int GetSteeringInput() {
    if (!CPad_GetPad || !CPad_GetSteeringUpDown)
        return 0;

    CPad* pad = CPad_GetPad(0);
    return pad ? CPad_GetSteeringUpDown(pad) : 0;
}

static CVector LocalToWorld(const CMatrix* mat, const CVector& local) {
    return {
        mat->GetRight().x * local.x + mat->GetForward().x * local.y + mat->GetUp().x * local.z,
        mat->GetRight().y * local.x + mat->GetForward().y * local.y + mat->GetUp().y * local.z,
        mat->GetRight().z * local.x + mat->GetForward().z * local.y + mat->GetUp().z * local.z
    };
}

static CVector WorldToLocal(const CMatrix* mat, const CVector& world) {
    return {
        mat->GetRight().x * world.x + mat->GetRight().y * world.y + mat->GetRight().z * world.z,
        mat->GetForward().x * world.x + mat->GetForward().y * world.y + mat->GetForward().z * world.z,
        mat->GetUp().x * world.x + mat->GetUp().y * world.y + mat->GetUp().z * world.z
    };
}

static float Clamp(float value, float low, float high) {
    return std::max(low, std::min(value, high));
}

static float Smoothstep(float current, float target, float t) {
    t = Clamp(t, 0.0f, 1.0f);
    t = t * t * (3.0f - 2.0f * t);
    return current + (target - current) * t;
}

static CVehicle* GetValidPlayerBike() {
    CVehicle* veh = FindPlayerVehicle(0, false);
    if (!veh)
        return nullptr;
    return (veh->IsSubBike() || veh->IsSubBMX()) ? veh : nullptr;
}

static float GetPhaseMultiplier(float airTime) {
    const auto& cfg = Main::g_modConfig;
    if (airTime < 1.0f) return cfg.phase1Multiplier;
    if (airTime < 2.0f) return cfg.phase2Multiplier;
    return cfg.phase3Multiplier;
}

struct AirState {
    float airTime = 0.0f;
    float pitchSpeed = 0.0f;
    uint32_t lastTimeMs = 0;
    bool active = false;

    void Reset() { *this = {}; }
};

static AirState s_air;

void OnGameProcess() {
    CVehicle* veh = GetValidPlayerBike();
    if (!veh) {
        s_air.Reset();
        return;
    }

    if (veh->GetNumContactWheels() != 0) {
        if (s_air.active)
            veh->m_nStatus = STATUS_PLAYER;
        s_air.Reset();
        return;
    }

    const uint32_t now = CTimer::GetTimeInMS();
    const float deltaMS = s_air.lastTimeMs
        ? static_cast<float>(now - s_air.lastTimeMs)
        : 0.0f;
    s_air.lastTimeMs = now;

    if (!s_air.active) {
        s_air.active = true;
        s_air.airTime = 0.0f;
        s_air.pitchSpeed = WorldToLocal(veh->GetMatrix(), veh->m_vecTurnSpeed).x;
    } else {
        s_air.airTime += deltaMS * 0.001f;
    }

    const auto& cfg = Main::g_modConfig;
    const int rawInput = GetSteeringInput();
    const float inputMagnitude = static_cast<float>(rawInput);

    float normalizedInput = Clamp(inputMagnitude / 128.0f, -1.0f, 1.0f);
    if (fabsf(normalizedInput) < cfg.inputDeadzone)
        normalizedInput = 0.0f;

    // Default sign is inverted to match the requested GTA V-like layout:
    // brake/reverse pitches forward; accelerate pitches backward.
    normalizedInput *= cfg.pitchInputSign;

    const float phaseMultiplier = GetPhaseMultiplier(s_air.airTime);
    const float targetPitchSpeed =
        normalizedInput * cfg.maxRotationSpeed * phaseMultiplier;

    const float transitionMS = cfg.rotationTransitionTime * 1000.0f;
    const float interpolation = transitionMS > 0.0f
        ? deltaMS / transitionMS
        : 1.0f;

    s_air.pitchSpeed = Smoothstep(s_air.pitchSpeed, targetPitchSpeed, interpolation);

    // Preserve yaw and roll angular velocity. Only replace the local pitch axis.
    CVector localTurnSpeed = WorldToLocal(veh->GetMatrix(), veh->m_vecTurnSpeed);
    localTurnSpeed.x = s_air.pitchSpeed;
    veh->m_vecTurnSpeed = LocalToWorld(veh->GetMatrix(), localTurnSpeed);

    if (normalizedInput != 0.0f || fabsf(s_air.pitchSpeed) > 0.00001f) {
        veh->m_nStatus = STATUS_PHYSICS;
    } else if (s_air.active) {
        veh->m_nStatus = STATUS_PLAYER;
    }
}

void Setup() {
    SET_TO(CPad_GetPad, aml->GetSym(Main::g_libGTASA, "_ZN4CPad6GetPadEi"));
    SET_TO(CPad_GetSteeringUpDown, aml->GetSym(Main::g_libGTASA, "_ZN4CPad17GetSteeringUpDownEv"));

    if (!CPad_GetPad) {
        logger->Error("Symbol not found: CPad::GetPad");
        return;
    }
    if (!CPad_GetSteeringUpDown) {
        logger->Error("Symbol not found: CPad::GetSteeringUpDown");
        return;
    }

    Events::gameProcessEvent += OnGameProcess;
    logger->Info("Air pitch control initialized.");
}

} // namespace Mod
