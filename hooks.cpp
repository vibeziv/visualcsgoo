#pragma once
#include "sdk.h"
#include "menu.cpp"
#include <d3d11.h>
#include <dxgi.h>
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

static ID3D11Device* gDevice = nullptr;
static ID3D11DeviceContext* gCtx = nullptr;
static ID3D11RenderTargetView* gRTV = nullptr;
static HWND gHwnd = nullptr;
static bool gInit = false;
static int frameCounter = 0;

typedef HRESULT(__stdcall* Present_t)(IDXGISwapChain*, UINT, UINT);
static Present_t oPresent = nullptr;
static void** gPresentVMT = nullptr;

static void WorldToScreen(Vec3 p, Vec2& out, float* m, int w, int h) {
    float cx = p.x * m[0] + p.y * m[1] + p.z * m[2] + m[3];
    float cy = p.x * m[4] + p.y * m[5] + p.z * m[6] + m[7];
    float cz = p.x * m[12] + p.y * m[13] + p.z * m[14] + m[15];
    if (cz < 0.01f) { out = { -1,-1 }; return; }
    out.x = (w / 2.f) + (cx / cz) * (w / 2.f);
    out.y = (h / 2.f) - (cy / cz) * (h / 2.f);
}

static bool IsVisible(uintptr_t e, uintptr_t lp) {
    Vec3 eye = RPM<Vec3>(lp + O.m_vecOrigin) + RPM<Vec3>(lp + O.m_vecViewOffset);
    uintptr_t bm = GetAbs(e + O.m_dwBoneMatrix);
    if (!bm) return false;
    Vec3 head = RPM<Vec3>(bm + HEAD * 0x30 + 0x0C);
    Vec3 dir{ head.x - eye.x, head.y - eye.y, head.z - eye.z };
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    if (len < 0.01f) return true;
    dir.x /= len; dir.y /= len; dir.z /= len;
    struct Filter { void* vmt; uintptr_t skip; };
    Filter f{ (void*)0x0, lp };
    char buf[256]{};
    return !((bool(__fastcall*)(void*, Vec3*, Vec3*, void*, int, void*))(engineBase + 0x2A0F30))(nullptr, &eye, &head, &f, 0, buf);
}

static void DrawESP() {
    if (!S.esp) return;
    if (++frameCounter % 2 != 0) return;
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);
    uintptr_t lp = RPM<uintptr_t>(clientBase + O.dwLocalPlayer);
    if (!lp) return;
    int myTeam = RPM<int>(lp + O.m_iTeamNum);
    float m[16]; ReadProcessMemory((HANDLE)-1, (LPCVOID)(clientBase + O.dwViewMatrix), m, sizeof(m), nullptr);

    for (int i = 1; i < 64; i++) {
        uintptr_t e = GetAbs(GetAbs(clientBase + O.dwEntityList) + i * 4);
        if (!e || e == lp) continue;
        if (RPM<int>(e + O.m_iHealth) <= 0) continue;
        if (RPM<int>(e + O.m_lifeState) != 0) continue;
        int team = RPM<int>(e + O.m_iTeamNum);
        bool vis = IsVisible(e, lp);

        ImU32 col;
        if (team != myTeam) col = vis ? IM_COL32(0, 255, 0, 255) : IM_COL32(255, 60, 60, 255);
        else {
            if (vis) continue;
            bool smoke = RPM<bool>(e + O.m_bInSmoke);
            col = smoke ? IM_COL32(0, 120, 255, 255) : IM_COL32(0, 0, 0, 255);
        }

        Vec3 origin = RPM<Vec3>(e + O.m_vecOrigin);
        Vec2 sp; WorldToScreen(origin, sp, m, w, h);
        if (sp.x < 0 || sp.y < 0) continue;

        uintptr_t bm = GetAbs(e + O.m_dwBoneMatrix);
        if (bm) {
            Vec3 head = RPM<Vec3>(bm + HEAD * 0x30 + 0x0C);
            Vec2 sh; WorldToScreen({ head.x,head.y,head.z + 6 }, sh, m, w, h);
            if (sh.x > 0 && sh.y > 0) {
                float bh = sp.y - sh.y, bw = bh * 0.45f;
                dl->AddRect(ImVec2(sh.x - bw / 2, sh.y), ImVec2(sh.x + bw / 2, sp.y), col, 0, 0, 1.5f);
                dl->AddText(ImVec2(sh.x - bw / 2, sh.y - 14), col, team != myTeam ? "enemy" : "ally");
            }
            if (S.skeleton) {
                const int pairs[][2] = { { 8,6 },{ 6,5 },{ 5,0 },{ 0,9 },{ 0,10 },{ 9,11 },{ 10,12 } };
                for (auto& p : pairs) {
                    Vec3 a = RPM<Vec3>(bm + p[0] * 0x30 + 0x0C);
                    Vec3 b = RPM<Vec3>(bm + p[1] * 0x30 + 0x0C);
                    Vec2 sa, sb; WorldToScreen(a, sa, m, w, h); WorldToScreen(b, sb, m, w, h);
                    if (sa.x > 0 && sb.x > 0) dl->AddLine(ImVec2(sa.x, sa.y), ImVec2(sb.x, sb.y), col, 1.f);
                }
            }
        }
        if (S.noflash) WPM<float>(lp + O.m_flFlashMaxAlpha, 0.f);
        if (S.radar) WPM<bool>(e + O.m_bSpotted, true);
    }
}

static HRESULT __stdcall hkPresent(IDXGISwapChain* sc, UINT sync, UINT flags) {
    if (!gInit) {
        sc->GetDevice(__uuidof(ID3D11Device), (void**)&gDevice);
        gDevice->GetImmediateContext(&gCtx);
        ID3D11Texture2D* bb; sc->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&bb);
        gDevice->CreateRenderTargetView(bb, nullptr, &gRTV); bb->Release();
        ImGui::CreateContext();
        ImGui_ImplWin32_Init(gHwnd);
        ImGui_ImplDX11_Init(gDevice, gCtx);
        gInit = true;
    }
    ImGui_ImplDX11_NewFrame(); ImGui_ImplWin32_NewFrame(); ImGui::NewFrame();
    gCtx->OMSetRenderTargets(1, &gRTV, nullptr);
    DrawESP(); DrawMenu();
    ImGui::Render(); ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    return oPresent(sc, sync, flags);
}

static void InitHooks() {
    WNDCLASSEXA wc = { sizeof(wc) };
    wc.lpfnWndProc = DefWindowProcA; wc.hInstance = GetModuleHandleA(nullptr);
    wc.lpszClassName = "dummy";
    RegisterClassExA(&wc);
    gHwnd = CreateWindowA("dummy", "", WS_OVERLAPPEDWINDOW, 0, 0, 100, 100, nullptr, nullptr, wc.hInstance, nullptr);

    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferCount = 1;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = gHwnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;

    IDXGISwapChain* sc; ID3D11Device* dev; ID3D11DeviceContext* ctx;
    D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
        D3D11_SDK_VERSION, &sd, &sc, &dev, nullptr, &ctx);

    gPresentVMT = *(void***)sc;
    oPresent = (Present_t)gPresentVMT[8];

    DWORD old;
    VirtualProtect(&gPresentVMT[8], sizeof(void*), PAGE_EXECUTE_READWRITE, &old);
    gPresentVMT[8] = (void*)&hkPresent;
    VirtualProtect(&gPresentVMT[8], sizeof(void*), old, &old);

    dev->Release(); ctx->Release(); sc->Release();
    DestroyWindow(gHwnd);
}

void DoPanic() {
    S.panic = true;
    S.aimbot = S.esp = S.skeleton = S.chams = S.glow = S.noflash = S.radar =
        S.skinchanger = S.bhop = S.norecoil = S.autostrafe = false;

    if (gPresentVMT) {
        DWORD old;
        VirtualProtect(&gPresentVMT[8], sizeof(void*), PAGE_EXECUTE_READWRITE, &old);
        gPresentVMT[8] = (void*)oPresent;
        VirtualProtect(&gPresentVMT[8], sizeof(void*), old, &old);
    }

    uintptr_t lp = RPM<uintptr_t>(clientBase + O.dwLocalPlayer);
    if (lp) {
        for (int i = 1; i < 8; i++) {
            uintptr_t wpn = GetAbs(lp + 0x2DF8 + i * 4);
            if (!wpn) continue;
            WPM<int>(wpn + O.m_iItemDefinitionIndex, 0);
            WPM<int>(wpn + O.m_nFallbackPaintKit, 0);
            WPM<float>(wpn + O.m_flFallbackWear, 0.f);
        }
        WPM<float>(lp + O.m_flFlashMaxAlpha, 255.f);
    }
    Sleep(200);
    FreeLibraryAndExitThread((HMODULE)GetModuleHandleA("CSGO_CHEAT.dll"), 0);
}