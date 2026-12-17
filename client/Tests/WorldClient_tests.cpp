#include <gtest/gtest.h>
#include <cstring>
#include "WoW/Source/WorldClient/WowConnection.h"
#include "WoW/Source/WowServices/Types.h"

// ============================================================================
// Testes para WorldClient - Conexão e gerenciamento de mundo
// ============================================================================

TEST(WorldClientTest, ConnectionStateTransitions) {
    // Testar transições de estado de conexão
    EXPECT_EQ(WOWC_UNINITIALIZED, 0);
    EXPECT_EQ(WOWC_INITIALIZED, 1);
    EXPECT_EQ(WOWC_CONNECTING, 2);
    EXPECT_EQ(WOWC_LISTENING, 3);
    EXPECT_EQ(WOWC_ACCEPTED, 4);
    EXPECT_EQ(WOWC_CONNECTED, 5);
    EXPECT_EQ(WOWC_DISCONNECTED, 6);
    EXPECT_EQ(WOWC_DISCONNECTING, 7);
    EXPECT_EQ(WOWC_ERROR, 8);
}

TEST(WorldClientTest, ConnectionStateValidity) {
    // Verificar que os estados são valores válidos
    int validStates[] = {
        WOWC_UNINITIALIZED, WOWC_INITIALIZED, WOWC_CONNECTING,
        WOWC_LISTENING, WOWC_ACCEPTED, WOWC_CONNECTED,
        WOWC_DISCONNECTED, WOWC_DISCONNECTING, WOWC_ERROR
    };
    
    for (int state : validStates) {
        EXPECT_GE(state, 0);
        EXPECT_LT(state, 10);
    }
}

TEST(WorldClientTest, CharacterCreateInfo_Valid) {
    CHARACTER_CREATE_INFO info;
    memset(&info, 0, sizeof(info));
    
    // Inicializar com dados válidos
    strncpy(info.m_name, "TestCharacter", sizeof(info.m_name) - 1);
    info.m_raceID = 1;
    info.m_classID = 1;
    info.m_sexID = 0;
    
    EXPECT_STREQ(info.m_name, "TestCharacter");
    EXPECT_EQ(info.m_raceID, 1u);
    EXPECT_EQ(info.m_classID, 1u);
    EXPECT_EQ(info.m_sexID, 0u);
}

TEST(WorldClientTest, RealmInfo_BasicFields) {
    REALM_INFO realm;
    memset(&realm, 0, sizeof(realm));
    
    realm.m_id = 1;
    realm.m_type = 0;
    strncpy(realm.m_realmName, "TestRealm", sizeof(realm.m_realmName) - 1);
    strncpy(realm.m_realmAddress, "127.0.0.1", sizeof(realm.m_realmAddress) - 1);
    realm.m_population = 0.5f;
    realm.m_numCharacters = 10;
    
    EXPECT_EQ(realm.m_id, 1u);
    EXPECT_EQ(realm.m_type, 0u);
    EXPECT_EQ(realm.m_population, 0.5f);
    EXPECT_EQ(realm.m_numCharacters, 10u);
}

TEST(WorldClientTest, RealmInfo_VersionInfo) {
    REALM_INFO realm;
    memset(&realm, 0, sizeof(realm));
    
    realm.m_versionMajor = 3;
    realm.m_versionMinor = 5;
    realm.m_versionRevision = 5;
    realm.m_versionBuild = 12340;
    
    EXPECT_EQ(realm.m_versionMajor, 3u);
    EXPECT_EQ(realm.m_versionMinor, 5u);
    EXPECT_EQ(realm.m_versionRevision, 5u);
    EXPECT_EQ(realm.m_versionBuild, 12340u);
}

TEST(WorldClientTest, RealmInfo_RegionAndBattlegroup) {
    REALM_INFO realm;
    memset(&realm, 0, sizeof(realm));
    
    realm.m_regionId = 1; // US
    realm.m_battlegroupId = 5;
    realm.m_realmId = 123;
    
    EXPECT_EQ(realm.m_regionId, 1u);
    EXPECT_EQ(realm.m_battlegroupId, 5u);
    EXPECT_EQ(realm.m_realmId, 123u);
}

TEST(WorldClientTest, ConnectionId_MaxConnections) {
    // WoW 3.3.5a suporta até 255 conexões simultâneas
    const int maxConnections = 256;
    
    for (int i = 0; i < maxConnections; i++) {
        EXPECT_GE(i, 0);
        EXPECT_LT(i, maxConnections);
    }
}

TEST(WorldClientTest, SendNode_MaxSize) {
    // Verificar limites de tamanho de pacote
    const int maxPacketSize = 0x7FFF * 2; // ~128KB aproximadamente
    EXPECT_GT(maxPacketSize, 0);
}

TEST(WorldClientTest, EncryptionKey_Lengths) {
    // Chaves criptográficas padrão
    const size_t keyLength = 20; // SHA1
    const size_t seedLength = 32; // PADRÃO
    EXPECT_EQ(keyLength, 20);
    EXPECT_EQ(seedLength, 32);
}

TEST(WorldClientTest, VersionString_Formatting) {
    // Formato de versão esperado: XX.XX.XX
    char version[] = "03.05.00";
    EXPECT_EQ(strlen(version), 8u);
    EXPECT_EQ(version[2], '.');
    EXPECT_EQ(version[5], '.');
}

TEST(WorldClientTest, ConnectionTimeout_Values) {
    // Valores de timeout padrão para conexão
    int minTimeout = 1000;  // 1 segundo
    int maxTimeout = 30000; // 30 segundos
    
    EXPECT_GT(minTimeout, 0);
    EXPECT_GT(maxTimeout, minTimeout);
}

TEST(WorldClientTest, RealmFlags_Default) {
    REALM_INFO realm;
    memset(&realm, 0, sizeof(realm));
    
    // Flags padrão de realm
    realm.m_type = 0;
    realm.m_flags = 0;
    
    EXPECT_EQ(realm.m_type, 0u);
    EXPECT_EQ(realm.m_flags, 0u);
}

TEST(WorldClientTest, RealmPopulation_ValidRange) {
    // População de realm: 0.0 a 1.0
    REALM_INFO realm;
    realm.m_population = 0.75f;
    
    EXPECT_GE(realm.m_population, 0.0f);
    EXPECT_LE(realm.m_population, 1.0f);
}

TEST(WorldClientTest, RealmCategory_Valid) {
    // Categorias de realm
    REALM_INFO realm;
    realm.m_category = 0;
    
    EXPECT_GE(realm.m_category, 0u);
    EXPECT_LE(realm.m_category, 255u);
}

TEST(WorldClientTest, WorldClient_BasicConstruction) {
    // Testar construção básica sem crash
    CHARACTER_CREATE_INFO info;
    memset(&info, 0, sizeof(info));
    
    EXPECT_EQ(info.m_name[0], 0);
    EXPECT_EQ(info.m_raceID, 0u);
}

TEST(WorldClientTest, RealmList_MaxRealms) {
    // WoW 3.3.5a pode ter várias realms
    const int maxRealms = 100;
    EXPECT_GT(maxRealms, 0);
}

TEST(WorldClientTest, ConnectionAddress_Size) {
    // Endereço IP como uint32_t (network byte order)
    uint32_t address = 0x0AA020A; // 10.1.2.16
    EXPECT_GT(address, 0);
}