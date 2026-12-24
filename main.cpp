#include "sdk.h"
#include "offsets.h"
#include "hooks.cpp"
#include <thread>
#include <chrono>

static uintptr_t gLastTarget = 0;
static std::chrono::steady_clock::time_point gTargetAcquired;

static void AimStep() {
    if (!S.aimbot) return;
    uintptr_t lp = RPM<uintptr_t>(clientBase + O.dwLocalPlayer);
    if (!lp) return;
    if (!(GetAsyncKeyState(S.aimKey) & 0x8000)) { gLastTarget = 0; return; }

    Vec3 va = RPM<Vec3>(engineBase + O.dwClientState_ViewAngles);
    Vec3 eye = RPM<Vec3>(lp + O.m_vecOrigin) + RPM<Vec3>(lp + O.m_vecViewOffset);
    int myTeam = RPM<int>(lp + O.m_iTeamNum);

    uintptr_t best = 0; float bestFov = (float)S.fov;
    for (int i = 1; i < 64; i++) {
        uintptr_t e = GetAbs(GetAbs(clientBase + O.dwEntityList) + i * 4);
        if (!e || e == lp) continue;
        if (RPM<int>(e + O.m_iTeamNum) == myTeam) continue;
        if (RPM<int>(e + O.m_iHealth) <= 0) continue;
        uintptr_t bm = GetAbs(e + O.m_dwBoneMatrix);
        if (!bm) continue;
        Vec3 bp = RPM<Vec3>(bm + S.bone * 0x30 + 0x0C);
        Vec3 ang = CalcAngle(eye, bp);
        float fov = sqrtf(powf(ang.x - va.x, 2) + powf(ang.y - va.y, 2));
        if (fov < bestFov) { bestFov = fov; best = e; }
    }
    if (!best) { gLastTarget = 0; return; }

    if (best != gLastTarget) {
        gLastTarget = best;
        gTargetAcquired = std::chrono::steady_clock::now();
        return;
    }
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - gTargetAcquired).count();
    if (elapsed < S.reaction) return;

    uintptr_t bm = GetAbs(best + O.m_dwBoneMatrix);
    Vec3 bp = RPM<Vec3>(bm + S.bone * 0x30 + 0x0C);
    Vec3 target = CalcAngle(eye, bp);
    Vec3 delta = Normalize({ target.x - va.x, target.y - va.y, 0 });
    Vec3 step{ delta.x / S.smooth, delta.y / S.smooth, 0 };
    if (S.humanize) {
        step.x += ((rand() % 100) / 100.f - 0.5f) * 0.3f;
        step.y += ((rand() % 100) / 100.f - 0.5f) * 0.3f;
    }
    if (S.delay > 0) std::this_thread::sleep_for(std::chrono::milliseconds(S.delay / 10));
    WPM<Vec3>(engineBase + O.dwClientState_ViewAngles, Normalize({ va.x + step.x, va.y + step.y, 0 }));
}

static void SkinStep() {
    if (!S.skinchanger) return;
    uintptr_t lp = RPM<uintptr_t>(clientBase + O.dwLocalPlayer);
    if (!lp) return;
    for (int slot = 0; slot < 8; slot++) {
        uintptr_t wpn = GetAbs(lp + 0x2DF8 + slot * 4);
        if (!wpn) continue;
        int id = RPM<int>(wpn + O.m_iItemDefinitionIndex);
        int pk = 0;
        if (id == 7 && S.akSkin) pk = S.akSkin;
        if (id == 16 && S.m4Skin) pk = S.m4Skin;
        if (id == 9 && S.awpSkin) pk = S.awpSkin;
        if (pk) {
            WPM<int>(wpn + O.m_nFallbackPaintKit, pk);
            WPM<int>(wpn + O.m_nFallbackSeed, 0);
            WPM<float>(wpn + O.m_flFallbackWear, 0.001f);
            WPM<int>(wpn + O.m_iItemIDHigh, -1);
            WPM<int>(wpn + O.m_iAccountID, 0);
        }
    }
    if (S.knifeId > 0) {
        uintptr_t knife = GetAbs(lp + 0x2DF8 + 2 * 4);
        if (knife) {
            WPM<int>(knife + O.m_iItemDefinitionIndex, S.knifeId);
            WPM<int>(knife + O.m_nFallbackPaintKit, S.skinKit);
            WPM<int>(knife + O.m_nFallbackSeed, 0);
            WPM<float>(knife + O.m_flFallbackWear, 0.001f);
            WPM<int>(knife + O.m_iItemIDHigh, -1);
            WPM<int>(knife + O.m_iAccountID, 0);
        }
    }
}

static void BhopStep() {
    if (!S.bhop) return;
    uintptr_t lp = RPM<uintptr_t>(clientBase + O.dwLocalPlayer);
    if (!lp) return;
    if (RPM<int>(lp + O.m_fFlags) & 1) WPM<int>(clientBase + O.dwForceJump, 6);
    else WPM<int>(clientBase + O.dwForceJump, 4);
}

static void NorecoilStep() {
    if (!S.norecoil) return;
    uintptr_t lp = RPM<uintptr_t>(clientBase + O.dwLocalPlayer);
    if (!lp) return;
    WPM<Vec3>(lp + O.m_aimPunchAngle, { 0,0,0 });
    WPM<Vec3>(lp + O.m_viewPunchAngle, { 0,0,0 });
}

static void Loop() {
    while (true) {
        if (S.panic) { Sleep(100); continue; }
        if (GetAsyncKeyState(S.panicKey) & 0x8000) { DoPanic(); continue; }
        if (GetAsyncKeyState(VK_F1) & 1) S.aimbot = !S.aimbot;
        if (GetAsyncKeyState(VK_F2) & 1) S.esp = !S.esp;
        if (GetAsyncKeyState(VK_F3) & 1) S.skinchanger = !S.skinchanger;
        if (GetAsyncKeyState(VK_F4) & 1) S.bhop = !S.bhop;
        AimStep(); SkinStep(); BhopStep(); NorecoilStep();
        Sleep(4);
    }
}

BOOL APIENTRY DllMain(HMODULE h, DWORD r, LPVOID) {
    if (r == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        while (!GetModuleHandleA("client.dll")) Sleep(100);
        InitOffsets(); LoadCfg(); InitHooks();
        std::thread(Loop).detach();
    }
    return TRUE;
}