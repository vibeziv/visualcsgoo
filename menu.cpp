#pragma once
#include "sdk.h"
#include "imgui.h"
#include "config.cpp"

static bool gMenuOpen = true;

static void Style() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 6; s.FrameRounding = 4; s.GrabRounding = 4;
    s.Colors[ImGuiCol_WindowBg] = ImVec4(0.06f, 0.06f, 0.08f, 0.96f);
    ImVec4 acc(0.48f, 0.18f, 0.75f, 1.0f);
    s.Colors[ImGuiCol_Button] = acc;
    s.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.58f, 0.28f, 0.85f, 1);
    s.Colors[ImGuiCol_ButtonActive] = ImVec4(0.38f, 0.08f, 0.65f, 1);
    s.Colors[ImGuiCol_Header] = acc;
    s.Colors[ImGuiCol_SliderGrab] = acc;
    s.Colors[ImGuiCol_CheckMark] = acc;
    s.Colors[ImGuiCol_TabSelected] = acc;
}

static void DrawMenu() {
    if (!gMenuOpen || S.panic) return;
    if (GetAsyncKeyState(VK_INSERT) & 1) gMenuOpen = !gMenuOpen;
    Style();
    ImGui::SetNextWindowSize({ 520, 480 }, ImGuiCond_FirstUseEver);
    ImGui::Begin("abusegpt // T-Cheat", &gMenuOpen, ImGuiWindowFlags_NoCollapse);
    if (ImGui::BeginTabBar("tabs")) {
        if (ImGui::BeginTabItem("Aim")) {
            ImGui::Checkbox("Aimbot", &S.aimbot);
            ImGui::Checkbox("Triggerbot", &S.trigger);
            ImGui::SliderInt("FOV", &S.fov, 1, 180);
            ImGui::SliderInt("Smooth", &S.smooth, 1, 30);
            ImGui::SliderInt("Delay ms", &S.delay, 0, 250);
            ImGui::SliderInt("Reaction ms", &S.reaction, 0, 500);
            ImGui::Checkbox("Humanize", &S.humanize);
            const char* bones[] = { "Pelvis","Chest","Neck","Head" };
            int bi = S.bone == 8 ? 3 : S.bone == 6 ? 2 : S.bone == 5 ? 1 : 0;
            if (ImGui::Combo("Bone", &bi, bones, 4)) S.bone = bi == 3 ? 8 : bi == 2 ? 6 : bi == 1 ? 5 : 0;
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Visuals")) {
            ImGui::Checkbox("ESP", &S.esp);
            ImGui::Checkbox("Skeleton", &S.skeleton);
            ImGui::Checkbox("Chams", &S.chams);
            ImGui::Checkbox("Glow", &S.glow);
            ImGui::Checkbox("NoFlash", &S.noflash);
            ImGui::Checkbox("Radar", &S.radar);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Skins")) {
            ImGui::Checkbox("Skinchanger", &S.skinchanger);
            static int ak = 0, m4 = 0, awp = 0, knife = 0, kp = 0;
            const char* akL[] = { "Default","Fire Serpent","Vulcan","Bloodsport","Neon Rider" };
            if (ImGui::Combo("AK-47", &ak, akL, 5)) S.akSkin = ak == 0 ? 0 : ak == 1 ? 180 : ak == 2 ? 302 : ak == 3 ? 474 : 524;
            const char* m4L[] = { "Default","Howl","Dragon King","Neo-Noir","The Emperor" };
            if (ImGui::Combo("M4A4", &m4, m4L, 5)) S.m4Skin = m4 == 0 ? 0 : m4 == 1 ? 309 : m4 == 2 ? 400 : m4 == 3 ? 480 : 695;
            const char* awpL[] = { "Default","Dragon Lore","Asiimov","Neo-Noir","Containment Breach" };
            if (ImGui::Combo("AWP", &awp, awpL, 5)) S.awpSkin = awp == 0 ? 0 : awp == 1 ? 279 : awp == 2 ? 344 : awp == 3 ? 475 : 736;
            const char* knL[] = { "Default","Karambit","Butterfly","M9 Bayonet","Bayonet" };
            if (ImGui::Combo("Knife", &knife, knL, 5)) S.knifeId = knife == 0 ? 0 : knife == 1 ? 507 : knife == 2 ? 515 : knife == 3 ? 508 : 509;
            const char* kpL[] = { "Default","Doppler","Fade","Tiger Tooth","Marble Fade" };
            if (ImGui::Combo("Knife Skin", &kp, kpL, 5)) S.skinKit = kp == 0 ? 0 : kp == 1 ? 415 : kp == 2 ? 38 : kp == 3 ? 409 : 413;
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Misc")) {
            ImGui::Checkbox("BHop", &S.bhop);
            ImGui::Checkbox("NoRecoil", &S.norecoil);
            ImGui::Checkbox("AutoStrafe", &S.autostrafe);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Config")) {
            if (ImGui::Button("Save")) SaveCfg();
            ImGui::SameLine();
            if (ImGui::Button("Load")) LoadCfg();
            ImGui::SameLine();
            if (ImGui::Button("PANIC")) { extern void DoPanic(); DoPanic(); }
            ImGui::Text("Panic: END | F1 Aim | F2 ESP | F3 Skins | F4 BHop");
            ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}