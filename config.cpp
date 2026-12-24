#include "sdk.h"
#include "json.hpp"
#include <fstream>

using json = nlohmann::json;

struct Settings {
    bool aimbot = false; int aimKey = VK_XBUTTON2; int fov = 40; int smooth = 8; int delay = 120;
    int reaction = 100;
    int bone = 8; bool humanize = true; bool trigger = false;
    bool esp = true; bool skeleton = true; bool chams = false; bool glow = false; bool noflash = true; bool radar = true;
    bool bhop = false; bool norecoil = true; bool autostrafe = false;
    bool skinchanger = false; int knifeId = 0; int skinKit = 0;
    int akSkin = 0, m4Skin = 0, awpSkin = 0;
    bool panic = false; int panicKey = VK_END;
};
static Settings S;
static const char* CFG = "C:\\cheat_cfg.json";

inline void SaveCfg() {
    json j = { { "aimbot",S.aimbot },{ "aimKey",S.aimKey },{ "fov",S.fov },{ "smooth",S.smooth },
        { "delay",S.delay },{ "reaction",S.reaction },{ "bone",S.bone },{ "humanize",S.humanize },
        { "trigger",S.trigger },{ "esp",S.esp },{ "skeleton",S.skeleton },{ "chams",S.chams },
        { "glow",S.glow },{ "noflash",S.noflash },{ "radar",S.radar },{ "bhop",S.bhop },
        { "norecoil",S.norecoil },{ "autostrafe",S.autostrafe },{ "skinchanger",S.skinchanger },
        { "knifeId",S.knifeId },{ "skinKit",S.skinKit },{ "akSkin",S.akSkin },{ "m4Skin",S.m4Skin },
        { "awpSkin",S.awpSkin } };
    std::ofstream(CFG) << j.dump(2);
}
inline void LoadCfg() {
    std::ifstream f(CFG); if (!f) return; json j; f >> j;
    S.aimbot = j.value("aimbot", false); S.aimKey = j.value("aimKey", VK_XBUTTON2);
    S.fov = j.value("fov", 40); S.smooth = j.value("smooth", 8); S.delay = j.value("delay", 120);
    S.reaction = j.value("reaction", 100); S.bone = j.value("bone", 8); S.humanize = j.value("humanize", true);
    S.trigger = j.value("trigger", false); S.esp = j.value("esp", true); S.skeleton = j.value("skeleton", true);
    S.chams = j.value("chams", false); S.glow = j.value("glow", false); S.noflash = j.value("noflash", true);
    S.radar = j.value("radar", true); S.bhop = j.value("bhop", false); S.norecoil = j.value("norecoil", true);
    S.autostrafe = j.value("autostrafe", false); S.skinchanger = j.value("skinchanger", false);
    S.knifeId = j.value("knifeId", 0); S.skinKit = j.value("skinKit", 0);
    S.akSkin = j.value("akSkin", 0); S.m4Skin = j.value("m4Skin", 0); S.awpSkin = j.value("awpSkin", 0);
}