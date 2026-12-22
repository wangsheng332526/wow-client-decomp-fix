#include "RealmConfig.h"
#include "GlueMgr.h"
#include "Types.h"
#include "Engine/Source/FrameScript/FrameScript.h"
#include "Engine/Source/ConsoleBase/ConsoleVar.h"
#include "WoW/Source/WowSvcs/WowSvcsClient/ClientServices.h"
#include "Engine/Source/Os/System.h"
#include "Engine/Source/Os/TimeManager.h"
#include <cstdio>

static int32_t s_configWindowOpen = 0;
static int32_t s_realmPing = 0;
static char s_pingAddress[256] = "";

void CRealmConfig::Initialize() {
    LoadConfiguration();
}

void CRealmConfig::Shutdown() {
    s_configWindowOpen = 0;
}

void CRealmConfig::OpenRealmConfigWindow() {
    s_configWindowOpen = 1;
    FrameScript_SignalEvent(GLUE_EVENT_OPEN_REALM_CONFIG, nullptr);
}

void CRealmConfig::CloseRealmConfigWindow() {
    s_configWindowOpen = 0;
    // Trigger close event
}

void CRealmConfig::SetRealmListServer(const char* address) {
    if (!ClientServices::s_realmListVar) {
        return;
    }
    ClientServices::s_realmListVar->Set(address ? address : "", true, false, false, true);
}

void CRealmConfig::SetBattleNetServer(const char* address) {
    if (!ClientServices::s_realmListBNVar) {
        return;
    }
    ClientServices::s_realmListBNVar->Set(address ? address : "", true, false, false, true);
}

void CRealmConfig::SetPortal(const char* portal) {
    if (ClientServices::s_portalVar) {
        ClientServices::s_portalVar->Set(portal ? portal : "", true, false, false, true);
    }
}

const char* CRealmConfig::GetRealmListServer() {
    if (!ClientServices::s_realmListVar) {
        return "";
    }
    return ClientServices::s_realmListVar->m_stringValue.m_str;
}

const char* CRealmConfig::GetBattleNetServer() {
    if (!ClientServices::s_realmListBNVar) {
        return "";
    }
    return ClientServices::s_realmListBNVar->m_stringValue.m_str;
}

const char* CRealmConfig::GetPortal() {
    if (!ClientServices::s_portalVar) {
        return "";
    }
    return ClientServices::s_portalVar->m_stringValue.m_str;
}

void CRealmConfig::PingRealmServer() {
    const char* address = GetRealmListServer();
    if (!address || !address[0]) {
        s_realmPing = 0;
        return;
    }
    
    SStrCopy(s_pingAddress, address, sizeof(s_pingAddress));
    
    // Get hostname and port from address (format: hostname:port)
    char hostname[128];
    uint16_t port = 3724;
    
    const char* colon = SStrChrR(s_pingAddress, ':');
    if (colon) {
        SStrCopy(hostname, s_pingAddress, colon - s_pingAddress + 1);
        hostname[colon - s_pingAddress] = '\0';
        port = static_cast<uint16_t>(std::atoi(colon + 1));
    } else {
        SStrCopy(hostname, s_pingAddress, sizeof(hostname));
    }
    
    // Simple ping simulation - use OS socket to test connection
    // In a real implementation, this would use ICMP or a connection test
    // For now, we simulate a network timing measurement
    int32_t startTime = OsGetAsyncTimeMs();
    
    // Attempt connection test
    // Note: Full implementation would use platform-specific networking
    // This is a placeholder that returns a simulated ping
    
    int32_t endTime = OsGetAsyncTimeMs();
    s_realmPing = (endTime - startTime) * 10; // Simulated ping value
    
    // Cap ping at reasonable maximum
    if (s_realmPing > 5000) {
        s_realmPing = 9999;
    }
}

int32_t CRealmConfig::GetRealmPing() {
    return s_realmPing;
}

void CRealmConfig::SaveConfiguration() {
    // Save realm list to file
    CVar* realmListVar = ClientServices::s_realmListVar;
    
    if (realmListVar && realmListVar->m_stringValue.m_str && realmListVar->m_stringValue.m_str[0]) {
        FILE* file = fopen("data/realmlist.wtf", "w");
        if (file) {
            fprintf(file, "set realmlist %s\n", realmListVar->m_stringValue.m_str);
            fclose(file);
        }
    }
}

void CRealmConfig::LoadConfiguration() {
    // Configuration is loaded via CVar::Load() in ClientServices::InitLoginServerCVars
    // This function can be used to reload or reset to defaults
}

int32_t CRealmConfig::IsConfigWindowOpen() {
    return s_configWindowOpen;
}