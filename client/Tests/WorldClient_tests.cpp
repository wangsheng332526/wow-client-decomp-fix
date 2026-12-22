#include <gtest/gtest.h>
#include <cstddef>
#include "WoW/Source/WowServices/Types.h"

// ============================================================================
// Testes de layout binario dos tipos de rede do cliente.
//
// Os offsets abaixo sao os documentados nos comentarios /* 0000 */ de Types.h,
// extraidos do Wow.exe 3.3.5a original. Se alguem mudar um campo (tipo/ordem), o
// cliente deixa de ser compativel com o binario e estes testes falham.
// Substituem testes tautologicos que apenas repetiam constantes do proprio teste.
// ============================================================================

TEST(WorldClientLayoutTest, CharacterCreateInfo) {
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_name), 0x0000u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_raceID), 0x0030u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_classID), 0x0031u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_sexID), 0x0032u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_skinID), 0x0033u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_faceID), 0x0034u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_hairStyleID), 0x0035u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_hairColorID), 0x0036u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_facialHairStyleID), 0x0037u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_outfitID), 0x0038u);
    EXPECT_EQ(sizeof(CHARACTER_CREATE_INFO), 0x0039u);
}

TEST(WorldClientLayoutTest, RealmInfo) {
    EXPECT_EQ(offsetof(REALM_INFO, m_id), 0x0000u);
    EXPECT_EQ(offsetof(REALM_INFO, m_type), 0x0004u);
    EXPECT_EQ(offsetof(REALM_INFO, m_flags), 0x0005u);
    EXPECT_EQ(offsetof(REALM_INFO, m_realmName), 0x0006u);
    EXPECT_EQ(offsetof(REALM_INFO, m_realmAddress), 0x0106u);
    EXPECT_EQ(offsetof(REALM_INFO, m_population), 0x0128u);
    EXPECT_EQ(offsetof(REALM_INFO, m_numCharacters), 0x012Cu);
    EXPECT_EQ(offsetof(REALM_INFO, m_category), 0x012Du);
    EXPECT_EQ(offsetof(REALM_INFO, m_regionId), 0x0130u);
    EXPECT_EQ(offsetof(REALM_INFO, m_battlegroupId), 0x0134u);
    EXPECT_EQ(offsetof(REALM_INFO, m_realmId), 0x0138u);
    EXPECT_EQ(offsetof(REALM_INFO, m_build), 0x013Cu);
    EXPECT_EQ(offsetof(REALM_INFO, m_otherFlags), 0x0140u);
    EXPECT_EQ(offsetof(REALM_INFO, m_versionMajor), 0x0141u);
    EXPECT_EQ(offsetof(REALM_INFO, m_versionMinor), 0x0142u);
    EXPECT_EQ(offsetof(REALM_INFO, m_versionRevision), 0x0143u);
    EXPECT_EQ(offsetof(REALM_INFO, m_versionBuild), 0x0144u);
    EXPECT_EQ(sizeof(REALM_INFO), 0x0148u);
}

TEST(WorldClientTypesTest, ConnectionStatesMatchBinary) {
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
