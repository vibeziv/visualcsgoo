#pragma once
#include "sdk.h"

inline void InitOffsets() {
    clientBase = (uintptr_t)GetModuleHandleA("client.dll");
    engineBase = (uintptr_t)GetModuleHandleA("engine.dll");
    O.dwLocalPlayer = 0xDEA964;
    O.dwEntityList = 0x4DFFF7C;
    O.dwViewMatrix = 0x4DFCFB4;
    O.dwClientState = 0x58CFC4;
    O.dwClientState_ViewAngles = 0x4D90;
    O.dwClientState_State = 0x108;
    O.dwForceJump = 0x51A4E0;
    O.m_dwBoneMatrix = 0x26A8;
    O.m_iHealth = 0x100;
    O.m_iTeamNum = 0xF4;
    O.m_lifeState = 0x25F;
    O.m_vecOrigin = 0x138;
    O.m_vecViewOffset = 0x108;
    O.m_aimPunchAngle = 0x302C;
    O.m_viewPunchAngle = 0x3020;
    O.m_iGlowIndex = 0xA438;
    O.m_flFlashMaxAlpha = 0xA41C;
    O.m_bSpotted = 0x93D;
    O.m_fFlags = 0x104;
    O.m_vecVelocity = 0x114;
    O.m_iItemDefinitionIndex = 0x2FAA;
    O.m_iEntityQuality = 0x2FAC;
    O.m_iItemIDHigh = 0x2FC0;
    O.m_iAccountID = 0x2FC8;
    O.m_nFallbackPaintKit = 0x3178;
    O.m_nFallbackSeed = 0x317C;
    O.m_flFallbackWear = 0x3180;
    O.m_nFallbackStatTrak = 0x3184;
    O.m_bInSmoke = 0x1C0;
}