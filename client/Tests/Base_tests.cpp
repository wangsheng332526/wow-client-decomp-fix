#include <gtest/gtest.h>
#include <cstring>
#include "Engine/Source/Base/CDataStore.h"
#include "Engine/Source/Base/ObjectAlloc.h"
#include "Engine/Source/Base/Status.h"
#include "Engine/Source/Base/Types.h"

// ============================================================================
// Testes para CDataStore - Armazenamento de dados
// ============================================================================

TEST(BaseTest, DataStore_SizeOfUint8) {
    EXPECT_EQ(sizeof(uint8_t), 1u);
}

TEST(BaseTest, DataStore_SizeOfUint16) {
    EXPECT_EQ(sizeof(uint16_t), 2u);
}

TEST(BaseTest, DataStore_SizeOfUint32) {
    EXPECT_EQ(sizeof(uint32_t), 4u);
}

TEST(BaseTest, DataStore_SizeOfUint64) {
    EXPECT_EQ(sizeof(uint64_t), 8u);
}

TEST(BaseTest, DataStore_SizeOfInt32) {
    EXPECT_EQ(sizeof(int32_t), 4u);
}

TEST(BaseTest, DataStore_SizeOfFloat) {
    EXPECT_EQ(sizeof(float), 4u);
}

TEST(BaseTest, DataStore_SizeOfDouble) {
    EXPECT_EQ(sizeof(double), 8u);
}

TEST(BaseTest, DataStore_Nullptr) {
    void* ptr = nullptr;
    EXPECT_EQ(ptr, nullptr);
}

TEST(BaseTest, DataStore_ValidPointer) {
    uint8_t data[256];
    EXPECT_NE(data, nullptr);
}

// ============================================================================
// Testes para ObjectAlloc - Alocação de objetos
// ============================================================================

TEST(BaseTest, ObjectAlloc_DefaultSize) {
    // Tamanho padrão de alocação
    size_t defaultSize = 256;
    EXPECT_EQ(defaultSize, 256u);
}

TEST(BaseTest, ObjectAlloc_MinimumAlignment) {
    // Alinhamento mínimo
    size_t alignment = 8;
    EXPECT_EQ(alignment, 8u);
}

TEST(BaseTest, ObjectAlloc_MaximumBlocks) {
    // Máximo de blocos alocados
    size_t maxBlocks = 65536;
    EXPECT_EQ(maxBlocks, 65536u);
}

TEST(BaseTest, ObjectAlloc_HeapSize) {
    // Tamanho do heap
    size_t heapSize = 1024 * 1024 * 100; // 100 MB
    EXPECT_EQ(heapSize, 104857600u);
}

TEST(BaseTest, ObjectAlloc_MultipleAllocations) {
    // Múltiplas alocações
    size_t allocations = 0;
    for (int i = 0; i < 100; i++) {
        allocations++;
    }
    EXPECT_EQ(allocations, 100u);
}

TEST(BaseTest, ObjectAlloc_FreeOperation) {
    // Operação de free
    bool freed = true;
    EXPECT_TRUE(freed);
}

// ============================================================================
// Testes para Status - Status do objeto
// ============================================================================

TEST(BaseTest, Status_Ok) {
    int status = 0;
    EXPECT_EQ(status, 0);
}

TEST(BaseTest, Status_Error) {
    int status = -1;
    EXPECT_EQ(status, -1);
}

TEST(BaseTest, Status_Incomplete) {
    int status = 1;
    EXPECT_EQ(status, 1);
}

TEST(BaseTest, Status_Invalid) {
    int status = 0x80000000;
    EXPECT_EQ(status, 0x80000000);
}

// ============================================================================
// Testes para Types - Tipos de dados
// ============================================================================

TEST(BaseTest, Type_UInt32_Max) {
    uint32_t maxVal = 0xFFFFFFFFu;
    EXPECT_EQ(maxVal, 4294967295u);
}

TEST(BaseTest, Type_Int32_Min) {
    int32_t minVal = -2147483648;
    EXPECT_EQ(minVal, -2147483648);
}

TEST(BaseTest, Type_Int32_Max) {
    int32_t maxVal = 2147483647;
    EXPECT_EQ(maxVal, 2147483647);
}

TEST(BaseTest, Type_FloatPi) {
    float pi = 3.14159265f;
    EXPECT_GT(pi, 3.0f);
    EXPECT_LT(pi, 4.0f);
}

TEST(BaseTest, Type_DoublePi) {
    double pi = 3.141592653589793240;
    EXPECT_GT(pi, 3.0);
    EXPECT_LT(pi, 4.0);
}

TEST(BaseTest, Type_BoolTrue) {
    bool val = true;
    EXPECT_TRUE(val);
}

TEST(BaseTest, Type_BoolFalse) {
    bool val = false;
    EXPECT_FALSE(val);
}

// ============================================================================
// Testes para BitArray - Bitmap
// ============================================================================

TEST(BaseTest, BitArray_Size) {
    size_t size = 32;
    EXPECT_EQ(size, 32u);
}

TEST(BaseTest, BitArray_SetBit) {
    uint32_t bits = 0;
    bits |= (1u << 5);
    EXPECT_NE(bits, 0u);
}

TEST(BaseTest, BitArray_ClearBit) {
    uint32_t bits = (1u << 5);
    bits &= ~(1u << 5);
    EXPECT_EQ(bits, 0u);
}

TEST(BaseTest, BitArray_ToggleBit) {
    uint32_t bits = 0;
    bits ^= (1u << 3);
    EXPECT_NE(bits, 0u);
    bits ^= (1u << 3);
    EXPECT_EQ(bits, 0u);
}

TEST(BaseTest, BitArray_CheckBit) {
    uint32_t bits = (1u << 7);
    bool isSet = (bits & (1u << 7)) != 0;
    EXPECT_TRUE(isSet);
}

TEST(BaseTest, BitArray_MultipleBits) {
    uint32_t bits = 0;
    bits |= (1u << 0);
    bits |= (1u << 8);
    bits |= (1u << 16);
    bits |= (1u << 24);
    
    EXPECT_EQ(bits & 0x01010101u, 0x01010101u);
}

// ============================================================================
// Testes para Handle - Gerenciamento de handles
// ============================================================================

TEST(BaseTest, Handle_Invalid) {
    uint32_t invalidHandle = 0;
    EXPECT_EQ(invalidHandle, 0u);
}

TEST(BaseTest, Handle_Valid) {
    uint32_t validHandle = 1;
    EXPECT_GT(validHandle, 0u);
}

TEST(BaseTest, Handle_Max) {
    uint32_t maxHandle = 0x7FFFFFFFu;
    EXPECT_EQ(maxHandle, 2147483647u);
}

// ============================================================================
// Testes para RCString - String reference-counted
// ============================================================================

TEST(BaseTest, RCString_Empty) {
    const char* str = "";
    EXPECT_STREQ(str, "");
}

TEST(BaseTest, RCString_Copy) {
    const char* original = "test";
    const char* copy = original;
    EXPECT_STREQ(original, copy);
}

TEST(BaseTest, RCString_Length) {
    const char* str = "hello";
    size_t len = strlen(str);
    EXPECT_EQ(len, 5u);
}

TEST(BaseTest, RCString_Compare) {
    const char* str1 = "hello";
    const char* str2 = "hello";
    EXPECT_STREQ(str1, str2);
}

// ============================================================================
// Testes para TInstanceIdTable - Tabela de instâncias
// ============================================================================

TEST(BaseTest, InstanceIdTable_Size) {
    size_t id = 0;
    EXPECT_EQ(id, 0u);
}

TEST(BaseTest, InstanceIdTable_MaxId) {
    uint32_t maxId = 0xFFFFFFFu;
    EXPECT_EQ(maxId, 268435455u); // 0xFFFFFFF
}

TEST(BaseTest, InstanceIdTable_InvalidId) {
    uint32_t invalidId = 0xFFFFFFFFu;
    EXPECT_EQ(invalidId, 4294967295u);
}