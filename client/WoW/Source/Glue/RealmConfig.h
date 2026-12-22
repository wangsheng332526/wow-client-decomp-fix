#ifndef WOW_SOURCE_GLUE_REALMCONFIG_H
#define WOW_SOURCE_GLUE_REALMCONFIG_H

#include <cstdint>

class CRealmConfig {
    public:
    static void Initialize();
    static void Shutdown();
    
    static void OpenRealmConfigWindow();
    static void CloseRealmConfigWindow();
    
    static void SetRealmListServer(const char* address);
    static void SetBattleNetServer(const char* address);
    static void SetPortal(const char* portal);
    
    static const char* GetRealmListServer();
    static const char* GetBattleNetServer();
    static const char* GetPortal();
    
    static void PingRealmServer();
    static int32_t GetRealmPing();
    
    static void SaveConfiguration();
    static void LoadConfiguration();
    
    static int32_t IsConfigWindowOpen();
};

// Script function declarations
void RealmConfigRegisterScriptFunctions();
void RealmConfigUnregisterScriptFunctions();

#endif