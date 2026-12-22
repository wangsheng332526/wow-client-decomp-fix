#include <gtest/gtest.h>
#include <cstring>
#include "WoW/Source/WowServices/BigInteger.h"

// ============================================================================
// Testes reais para BigInteger - aritmetica de precisao arbitraria usada na
// autenticacao (SRP6). Substituem testes tautologicos que apenas repetiam
// constantes do proprio teste.
// ============================================================================

namespace {

// RAII para nao vazar os BigInteger em caso de EXPECT_* falso.
class BigInt {
    public:
    BigInteger m_value;

    explicit BigInt(uint32_t value) : m_value(BigIntegerFromInt(value)) {}
    BigInt(const void* data, uint32_t bytes) : m_value(BigIntegerFromBytes(data, bytes)) {}
    ~BigInt() {
        if (this->m_value) {
            BigIntegerFree(this->m_value);
        }
    }

    operator BigInteger() const {
        return this->m_value;
    }
};

} // namespace

TEST(BigIntegerTest, BitLenFromInt) {
    EXPECT_EQ(BigIntegerBitLen(BigInt(1)), 1u);
    EXPECT_EQ(BigIntegerBitLen(BigInt(255)), 8u);
    EXPECT_EQ(BigIntegerBitLen(BigInt(256)), 9u);
    EXPECT_EQ(BigIntegerBitLen(BigInt(65535)), 16u);
}

TEST(BigIntegerTest, Add) {
    BigInt a(2);
    BigInt b(3);
    BigInt result(0);

    BigIntegerAdd(result, a, b);

    EXPECT_EQ(BigIntegerCmpInt(result, 5), 0);
    EXPECT_GT(BigIntegerCmpInt(result, 4), 0);
    EXPECT_LT(BigIntegerCmpInt(result, 6), 0);
}

TEST(BigIntegerTest, AddInt) {
    BigInt a(5);
    BigInt result(0);

    BigIntegerAddInt(result, a, 10);

    EXPECT_EQ(BigIntegerCmpInt(result, 15), 0);
}

TEST(BigIntegerTest, Sub) {
    BigInt a(10);
    BigInt b(3);
    BigInt result(0);

    BigIntegerSub(result, a, b);

    EXPECT_EQ(BigIntegerCmpInt(result, 7), 0);
}

TEST(BigIntegerTest, Mul) {
    BigInt a(6);
    BigInt b(7);
    BigInt result(0);

    BigIntegerMul(result, a, b);

    EXPECT_EQ(BigIntegerCmpInt(result, 42), 0);
}

TEST(BigIntegerTest, Mod) {
    BigInt value(42);
    BigInt modulus(5);
    BigInt result(0);

    // SBigMod escreve o resto no primeiro argumento: result = value % modulus.
    BigIntegerMod(result, value, modulus);

    EXPECT_EQ(BigIntegerCmpInt(result, 2), 0);
}

TEST(BigIntegerTest, ModExp) {
    // 2^10 mod 1000 = 24
    BigInt base(2);
    BigInt exponent(10);
    BigInt modulus(1000);
    BigInt result(0);

    // SBigPowMod escreve o resultado no primeiro argumento.
    BigIntegerModExp(result, base, exponent, modulus);

    EXPECT_EQ(BigIntegerCmpInt(result, 24), 0);
}

TEST(BigIntegerTest, Cmp) {
    BigInt a(100);
    BigInt b(200);

    EXPECT_LT(BigIntegerCmp(a, b), 0);
    EXPECT_GT(BigIntegerCmp(b, a), 0);
    EXPECT_EQ(BigIntegerCmp(a, a), 0);
}

TEST(BigIntegerTest, BytesRoundTrip) {
    const uint8_t input[4] = { 0x12, 0x34, 0x56, 0x78 };
    BigInt value(input, sizeof(input));

    uint8_t output[4] = {};
    EXPECT_EQ(BigIntegerToBytes(value, output, sizeof(output)), sizeof(output));
    EXPECT_EQ(memcmp(input, output, sizeof(input)), 0);
}
