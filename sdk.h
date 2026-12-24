#pragma once
#include <Windows.h>
#include <cstdint>
#include <cmath>
#include <string>

struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };

struct Offsets {
    uintptr_t dwLocalPlayer, dwEntityList, dwViewMatrix, dwClientState,
        dwClientState_ViewAngles, dwClientState_State,
        dwForceJump, m_dwBoneMatrix, m_iHealth, m_iTeamNum,
        m_lifeState, m_vecOrigin, m_vecViewOffset, m_aimPunchAngle,
        m_viewPunchAngle, m_iGlowIndex, m_flFlashMaxAlpha, m_bSpotted,
        m_fFlags, m_vecVelocity, m_iItemDefinitionIndex, m_iEntityQuality,
        m_iItemIDHigh, m_iAccountID, m_nFallbackPaintKit, m_nFallbackSeed,
        m_flFallbackWear, m_nFallbackStatTrak, m_bInSmoke;
};

static Offsets O;
static uintptr_t clientBase, engineBase;

template<typename T> T RPM(uintptr_t a) {
    T v{}; ReadProcessMemory((HANDLE)-1, (LPCVOID)a, &v, sizeof(T), nullptr); return v;
}
template<typename T> void WPM(uintptr_t a, T v) {
    WriteProcessMemory((HANDLE)-1, (LPVOID)a, &v, sizeof(T), nullptr);
}
inline uintptr_t GetAbs(uintptr_t addr) { return RPM<uintptr_t>(addr); }
inline uintptr_t GetAbs(uintptr_t b, uintptr_t o) { return RPM<uintptr_t>(b + o); }

enum Bone : int { HEAD = 8, NECK = 6, CHEST = 5, PELVIS = 0 };

inline Vec3 Normalize(Vec3 a) {
    while (a.x > 180) a.x -= 360; while (a.x < -180) a.x += 360;
    while (a.y > 180) a.y -= 360; while (a.y < -180) a.y += 360;
    return a;
}
inline Vec3 CalcAngle(Vec3 src, Vec3 dst) {
    Vec3 d{ dst.x - src.x, dst.y - src.y, dst.z - src.z };
    float hyp = sqrtf(d.x * d.x + d.y * d.y);
    return { -asinf(d.z / hyp) * 57.2957795f, atan2f(d.y,d.x) * 57.2957795f, 0.f };
}
inline Vec3 operator+(Vec3 a, Vec3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
