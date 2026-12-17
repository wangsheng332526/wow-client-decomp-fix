// Win32-only stubs.
//
// The real implementations of these live in Win64-only sources
// (WoW/Source/Win64/BotCheck.cpp, WoW/Source/Glue/Win64/PatchDownloadGlue.cpp,
// WoW/Source/Battlenet/... and friends). Win32 is only used to verify struct
// layouts against the original 32-bit Wow.exe, so these are inert.
//
// This file only exists in the Win32 configuration (the CMake globs of
// WoW/Source and Tools/WowClient select Win32/*.cpp for 32-bit builds).

#include <cstdint>
#include "WoW/Source/Client.h"
#include "WoW/Source/Battlenet/Battlenet.h"
#include "WoW/Source/Glue/CGlueMgr.h"
#include "WoW/Source/WowServices/BattlenetLogin.h"
#include "WoW/Source/WowSvcs/WowSvcsClient/AccountData.h"
#include "WoW/Source/WowSvcs/WowSvcsClient/FriendList.h"

int32_t GatherAdditionalChecks(uint8_t* check1, uint8_t* check2, uint8_t* check3) {
    if (check1) {
        *check1 = 0;
    }

    if (check2) {
        *check2 = 0;
    }

    if (check3) {
        *check3 = 0;
    }

    return 0;
}

void InitTokenSeed(const uint8_t* key) {
    (void)key;
}

void AdditionalCheck1() {
}

int32_t Packet_SMSG_CHECK_FOR_BOTS(void* param, NETMESSAGE msgId, uint32_t time, CDataStore* msg) {
    (void)param;
    (void)msgId;
    (void)time;
    (void)msg;

    return 1;
}

void LoadEncryptedModule(const uint8_t* key, uint32_t length, void (*callback)()) {
    (void)key;
    (void)length;
    (void)callback;
}

bool CGlueMgr::PatchDownloadExecuteCommand(const char* path, const char* arguments) {
    (void)path;
    (void)arguments;

    return false;
}

uint32_t BattlenetApplication::Resolve(uint32_t token, const char* hostname) {
    (void)token;
    (void)hostname;

    return 0;
}

Battlenet::Library* Battlenet::Library::Load(const char* path, Battlenet::Allocator& allocator) {
    (void)path;
    (void)allocator;

    return nullptr;
}
