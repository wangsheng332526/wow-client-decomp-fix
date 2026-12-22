#include <gtest/gtest.h>
#include <cstring>
#include "Engine/Source/Storm/H/storm.h"

// ============================================================================
// Testes reais para SARC4 - cifra de fluxo usada na autenticacao/conexao.
// Substituem testes tautologicos que so repetiam constantes do proprio teste.
// ============================================================================

TEST(Arc4Test, RfcKnownVector) {
    // RC4 com chave "Key" e texto "Plaintext" -> BBF316E8D940AF0AD3.
    const char key[] = "Key";
    const uint8_t expected[] = { 0xBB, 0xF3, 0x16, 0xE8, 0xD9, 0x40, 0xAF, 0x0A, 0xD3 };

    SARC4Key keyState = {};
    SARC4PrepareKey(key, sizeof(key) - 1, &keyState);

    uint8_t buffer[] = "Plaintext";
    SARC4Key outState = {};
    SARC4ProcessBuffer(buffer, sizeof(buffer) - 1, &keyState, &outState);

    EXPECT_EQ(memcmp(buffer, expected, sizeof(expected)), 0);
}

TEST(Arc4Test, EncryptDecryptRoundTrip) {
    const char key[] = "wow-key";
    const uint8_t plain[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    uint8_t cipher[8];
    memcpy(cipher, plain, sizeof(plain));

    SARC4Key keyState = {};
    SARC4PrepareKey(key, sizeof(key) - 1, &keyState);
    SARC4Key outState = {};
    SARC4ProcessBuffer(cipher, sizeof(cipher), &keyState, &outState);
    EXPECT_NE(memcmp(cipher, plain, sizeof(plain)), 0);

    // Decifra reiniciando o keystream com a mesma chave.
    SARC4Key decryptKey = {};
    SARC4PrepareKey(key, sizeof(key) - 1, &decryptKey);
    SARC4Key decryptOut = {};
    SARC4ProcessBuffer(cipher, sizeof(cipher), &decryptKey, &decryptOut);

    EXPECT_EQ(memcmp(cipher, plain, sizeof(plain)), 0);
}

TEST(Arc4Test, InPlaceAdvancesState) {
    // inKey == outKey deve funcionar e avancar o estado.
    SARC4Key state = {};
    SARC4PrepareKey("k", 1, &state);

    uint8_t a[4] = {};
    uint8_t b[4] = {};
    SARC4ProcessBuffer(a, sizeof(a), &state, &state);
    SARC4ProcessBuffer(b, sizeof(b), &state, &state);

    EXPECT_NE(memcmp(a, b, sizeof(a)), 0);
}
