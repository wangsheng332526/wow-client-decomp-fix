#include <gtest/gtest.h>
#include "WoW/Source/Object/WGUID.h"
#include "Engine/Source/Base/CDataStore.h"

// ============================================================================
// Testes reais para WGUID/SmartGUID - identidade de objetos e serializacao
// compacta de GUID usada nos pacotes de rede.
// Substituem testes tautologicos que so repetiam constantes do proprio teste.
// ============================================================================

TEST(WGUIDTest, EqualityAndBool) {
    WOWGUID a{ 42 };
    WOWGUID b{ 42 };
    WOWGUID c{ 7 };

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a != c);
    EXPECT_TRUE(static_cast<bool>(a));
    EXPECT_FALSE(static_cast<bool>(WOWGUID{ 0 }));
}

TEST(SmartGUIDTest, RoundTripSparse) {
    CDataStore msg;
    SmartGUID original;
    original.m_guid = 0x0000000000001234ull;
    original.Put(msg);
    msg.Finalize();

    // 1 byte de mascara + 2 bytes nao nulos.
    EXPECT_EQ(msg.m_size, 3u);

    SmartGUID decoded;
    msg >> decoded;

    EXPECT_EQ(decoded.m_guid, original.m_guid);
}

TEST(SmartGUIDTest, RoundTripFull) {
    CDataStore msg;
    SmartGUID original;
    original.m_guid = 0x0102030405060708ull;
    msg << original;
    msg.Finalize();

    // Mascara + os 8 bytes.
    EXPECT_EQ(msg.m_size, 9u);

    SmartGUID decoded;
    msg >> decoded;

    EXPECT_EQ(decoded.m_guid, 0x0102030405060708ull);
}

TEST(SmartGUIDTest, ZeroEncodesAsMaskOnly) {
    CDataStore msg;
    SmartGUID zero;
    zero.m_guid = 0;
    zero.Put(msg);
    msg.Finalize();

    EXPECT_EQ(msg.m_size, 1u);

    SmartGUID decoded;
    decoded.m_guid = 0xFFFFFFFFFFFFFFFFull;
    msg >> decoded;

    EXPECT_EQ(decoded.m_guid, 0u);
}

TEST(SmartGUIDTest, MaskMatchesNonZeroBytes) {
    CDataStore msg;
    SmartGUID guid;
    guid.m_guid = 0x000000000000FF00ull;
    guid.Put(msg);
    msg.Finalize();

    uint8_t mask = 0;
    msg.Get(mask);
    EXPECT_EQ(mask, 0x02u); // so o byte 1 e diferente de zero

    uint8_t byte = 0;
    msg.Get(byte);
    EXPECT_EQ(byte, 0xFFu);
}
