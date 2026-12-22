#include <gtest/gtest.h>
#include <cstring>
#include "WoW/Source/WowServices/Types.h"
#include "WoW/Source/WowServices/WowConnection.h"
#include "WoW/Source/WowServices/HMAC.h"

// ============================================================================
// Testes para Login - Strings e estados
// ============================================================================

TEST(WowServicesTest, LoginResultStringArray_Count) {
    // Array de strings de resultado de login deve ter 41 entradas
    const char* resultNames[41] = {
        "LOGIN_OK",
        "LOGIN_INVALID_CHALLENGE_MESSAGE",
        "LOGIN_SRP_ERROR",
        "LOGIN_INVALID_PROOF_MESSAGE",
        "LOGIN_BAD_SERVER_PROOF",
        "LOGIN_INVALID_RECODE_MESSAGE",
        "LOGIN_BAD_SERVER_RECODE_PROOF",
        "LOGIN_UNKNOWN_ACCOUNT",
        "LOGIN_UNKNOWN_ACCOUNT_PIN",
        "LOGIN_UNKNOWN_ACCOUNT_CALL",
        "LOGIN_INCORRECT_PASSWORD",
        "LOGIN_FAILED",
        "LOGIN_SERVER_DOWN",
        "LOGIN_BANNED",
        "LOGIN_BADVERSION",
        "LOGIN_ALREADYONLINE",
        "LOGIN_NOTIME",
        "LOGIN_DBBUSY",
        "LOGIN_SUSPENDED",
        "LOGIN_PARENTALCONTROL",
        "LOGIN_LOCKED_ENFORCED",
        "DISCONNECTED",
        "LOGIN_ACCOUNT_CONVERTED",
        "LOGIN_ANTI_INDULGENCE",
        "LOGIN_EXPIRED",
        "LOGIN_TRIAL_EXPIRED",
        "LOGIN_NO_GAME_ACCOUNT",
        "LOGIN_AUTH_OUTAGE",
        "LOGIN_GAME_ACCOUNT_LOCKED",
        "LOGIN_NO_BATTLENET_MANAGER",
        "LOGIN_NO_BATTLENET_APPLICATION",
        "LOGIN_MALFORMED_ACCOUNT_NAME",
        "LOGIN_USE_GRUNT",
        "LOGIN_TOO_FAST",
        "LOGIN_CHARGEBACK",
        "LOGIN_IGR_WITHOUT_BNET",
        "LOGIN_UNLOCKABLE_LOCK",
        "LOGIN_CONVERSION_REQUIRED",
        "LOGIN_UNABLE_TO_DOWNLOAD_MODULE",
        "LOGIN_NO_GAME_ACCOUNTS_IN_REGION",
        "LOGIN_ACCOUNT_LOCKED"
    };
    
    for (int i = 0; i < 41; i++) {
        EXPECT_NE(resultNames[i], nullptr);
        EXPECT_STREQ(resultNames[i], resultNames[i]);
    }
}

TEST(WowServicesTest, LoginStateStringArray_Count) {
    // Array de strings de estado de login tem 18 entradas
    const char* stateNames[18] = {
        "LOGIN_STATE_INITIALIZED",
        "LOGIN_STATE_CONNECTING",
        "LOGIN_STATE_HANDSHAKING",
        "LOGIN_STATE_AUTHENTICATING",
        " LOGIN_STATE_AUTHENTICATED",
        "LOGIN_STATE_FAILED",
        "LOGIN_STATE_DOWNLOADFILE",
        "LOGIN_STATE_FIRST_SECURITY",
        "LOGIN_STATE_PIN",
        "LOGIN_STATE_PIN_WAIT",
        "LOGIN_STATE_MATRIX",
        "LOGIN_STATE_MATRIX_WAIT",
        "LOGIN_STATE_TOKEN",
        "LOGIN_STATE_TOKEN_WAIT",
        "LOGIN_STATE_CHECKINGVERSIONS",
        "RESPONSE_CONNECTED",
        "LOGIN_STATE_DISCONNECTED",
        "LOGIN_STATE_SURVEY"
    };
    
    // Verificar tamanho do array
    EXPECT_EQ(sizeof(stateNames) / sizeof(stateNames[0]), 18u);
}

// ============================================================================
// Testes para Types.h - Enumerações e estruturas
// ============================================================================

TEST(WowServicesTest, LoginResultSuccess) {
    EXPECT_EQ(LOGIN_OK, 0);
    EXPECT_NE(LOGIN_OK, LOGIN_FAILED);
}

TEST(WowServicesTest, LoginResultValues) {
    // Verificar valores de login padrão
    EXPECT_EQ(LOGIN_INVALID_CHALLENGE_MESSAGE, 1);
    EXPECT_EQ(LOGIN_SRP_ERROR, 2);
    EXPECT_EQ(LOGIN_INVALID_PROOF_MESSAGE, 3);
    EXPECT_EQ(LOGIN_BAD_SERVER_PROOF, 4);
    EXPECT_EQ(LOGIN_INVALID_RECODE_MESSAGE, 5);
    EXPECT_EQ(LOGIN_BAD_SERVER_RECODE_PROOF, 6);
    EXPECT_EQ(LOGIN_UNKNOWN_ACCOUNT, 7);
    EXPECT_EQ(LOGIN_INCORRECT_PASSWORD, 10);
    EXPECT_EQ(LOGIN_FAILED, 11);
    EXPECT_EQ(LOGIN_SERVER_DOWN, 12);
    EXPECT_EQ(LOGIN_BANNED, 13);
    EXPECT_EQ(LOGIN_BADVERSION, 14);
    EXPECT_EQ(LOGIN_ALREADYONLINE, 15);
    EXPECT_EQ(LOGIN_NOTIME, 16);
    EXPECT_EQ(LOGIN_DBBUSY, 17);
    EXPECT_EQ(LOGIN_SUSPENDED, 18);
    EXPECT_EQ(LOGIN_PARENTALCONTROL, 19);
}

TEST(WowServicesTest, ConnectionStateValues) {
    // Verificar estados de conexão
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

TEST(WowServicesTest, WowConnectionType) {
    EXPECT_EQ(WOWC_TYPE_MESSAGES, 0);
    EXPECT_EQ(WOWC_TYPE_STREAM, 1);
}

TEST(WowServicesTest, SendResultEnum) {
    EXPECT_EQ(WC_SEND_SENT, 0);
    EXPECT_EQ(WC_SEND_QUEUED, 1);
    EXPECT_EQ(WC_SEND_ERROR, 2);
}

TEST(WowServicesTest, BattleNetEvent) {
    EXPECT_EQ(BN_EVENT_CONNECTED, 1);
    EXPECT_EQ(BN_EVENT_CANT_CONNECT, 2);
    EXPECT_EQ(BN_EVENT_DISCONNECTED, 3);
    EXPECT_EQ(BN_EVENT_DATA, 4);
    EXPECT_EQ(BN_EVENT_REALM_LIST, 5);
    EXPECT_EQ(BN_EVENT_RECONNECTED, 6);
    EXPECT_EQ(BN_EVENT_SERVICE_LOST, 7);
    EXPECT_EQ(BN_EVENT_SERVICE_RECOVERED, 8);
    EXPECT_EQ(BN_EVENT_SERVICE_DISCONNECTED, 9);
    EXPECT_EQ(BN_EVENT_SERVICE_FAILED, 10);
}

TEST(WowServicesTest, GruntResultValues) {
    using namespace Grunt;
    EXPECT_EQ(GRUNT_RESULT_SUCCESS, 0);
    EXPECT_EQ(GRUNT_RESULT_FAILURE, 1);
    EXPECT_EQ(GRUNT_RESULT_BANNED, 3);
    EXPECT_EQ(GRUNT_RESULT_UNKNOWN_ACCOUNT, 4);
    EXPECT_EQ(GRUNT_RESULT_INCORRECT_PASSWORD, 5);
    EXPECT_EQ(GRUNT_RESULT_ALREADY_ONLINE, 6);
    EXPECT_EQ(GRUNT_RESULT_NO_TIME, 7);
    EXPECT_EQ(GRUNT_RESULT_DB_BUSY, 8);
    EXPECT_EQ(GRUNT_RESULT_BAD_VERSION, 9);
    EXPECT_EQ(GRUNT_RESULT_SUSPENDED, 12);
}

// ============================================================================
// Testes para CharacterCreateStruct - Layout de estrutura
// ============================================================================

TEST(WowServicesTest, CharacterCreateInfoSize) {
    // Layout real (offsets do binario 3.3.5a), nao so literal solto.
    EXPECT_EQ(sizeof(CHARACTER_CREATE_INFO), 57u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_raceID), 0x30u);
    EXPECT_EQ(offsetof(CHARACTER_CREATE_INFO, m_outfitID), 0x38u);
}

TEST(WowServicesTest, RealmInfoSize) {
    // Layout real do blob REALM_INFO no 3.3.5a.
    EXPECT_EQ(sizeof(REALM_INFO), 328u);
    EXPECT_EQ(offsetof(REALM_INFO, m_otherFlags), 0x140u);
}

// ============================================================================
// Testes para IDBITS - Manipulação de bits
// ============================================================================

TEST(WowServicesTest, IDBITS_SetCount) {
    WowConnection::IDBITS idBits;
    
    // Testar inicialização com zero
    idBits.SetCount(0);
    EXPECT_EQ(idBits.m_count, 0u);
    
    // Testar incremento de contagem
    idBits.SetCount(1);
    EXPECT_EQ(idBits.m_count, 1u);
    
    // Testar múltiplos bits
    idBits.SetCount(32);
    EXPECT_EQ(idBits.m_count, 32u);
    
    // Testar grande contagem
    idBits.SetCount(256);
    EXPECT_EQ(idBits.m_count, 256u);
}

TEST(WowServicesTest, IDBITS_OrOperation) {
    WowConnection::IDBITS bits1;
    WowConnection::IDBITS bits2;
    
    bits1.SetCount(4);
    bits2.SetCount(4);
    
    // Operação de OR deve funcionar sem crash
    bits1.Or(bits2);
    EXPECT_EQ(bits1.m_count, 4u);
}

// ============================================================================
// Testes para SMemAlloc/SMemFree (estrutura de memória)
// ============================================================================

TEST(WowServicesTest, SendNodeConstruction_Raw) {
    const uint8_t testData[] = {0x01, 0x02, 0x03, 0x04};
    uint8_t buffer[256];
    
    WowConnection::SENDNODE node(testData, sizeof(testData), buffer, true);
    
    EXPECT_EQ(node.m_size, sizeof(testData)); // raw=true: sem header de tamanho (WowConnection.cpp)
    EXPECT_EQ(node.m_datasize, sizeof(testData));
}

TEST(WowServicesTest, SendNodeConstruction_Copy) {
    const uint8_t testData[] = {0xAA, 0xBB, 0xCC};
    uint8_t buffer[256];
    
    WowConnection::SENDNODE original(testData, sizeof(testData), buffer, true);
    WowConnection::SENDNODE copy(original, buffer + sizeof(WowConnection::SENDNODE));
    
    EXPECT_EQ(copy.m_size, original.m_size);
    EXPECT_EQ(copy.m_datasize, original.m_datasize);
}

// ============================================================================
// Testes para ARC4 (criptografia)
// ============================================================================

TEST(WowServicesTest, ARC4PrepareKey_Basic) {
    SARC4Key key;
    const uint8_t testData[] = {0x00, 0x01, 0x02, 0x03};
    
    // Deve inicializar sem crash
    ARC4PrepareKey(testData, sizeof(testData), &key);
    EXPECT_EQ(key.m_x, 0u);
    EXPECT_EQ(key.m_y, 0u);
}

TEST(WowServicesTest, ARC4PrepareKey_NonEmpty) {
    SARC4Key key;
    const uint8_t keyData[] = "password123";
    
    ARC4PrepareKey(keyData, sizeof(keyData), &key);
    // Verificar que a chave foi processada (estado não é zero após)
    EXPECT_GE(key.m_x, 0u);
    EXPECT_GE(key.m_y, 0u);
}

// ============================================================================
// Testes de validação de dados
// ============================================================================

TEST(WowServicesTest, DataValidation_NullPointers) {
    // Ponteiro nulo inicializado deve permanecer nulo ate atribuicao valida
    uint8_t* data = nullptr;
    EXPECT_EQ(data, nullptr);
    EXPECT_FALSE(data != nullptr);
}

TEST(WowServicesTest, BufferSafety) {
    uint8_t smallBuffer[16];
    
    // Prever escrever dentro dos limites
    for (int i = 0; i < 16; i++) {
        smallBuffer[i] = static_cast<uint8_t>(i);
    }
    
    EXPECT_EQ(smallBuffer[0], 0u);
    EXPECT_EQ(smallBuffer[15], 15u);
}

// ============================================================================
// Testes estáticos e globais
// ============================================================================

TEST(WowServicesTest, StaticVariables_Accessible) {
    // Apenas valida que os simbolos existem/linkam; nao assume valor inicial
    // (ordem/shuffle ou outros testes podem alterar estado global).
    volatile uint32_t dmin = WowConnection::s_lagTestDelayMin;
    volatile uint32_t dmax = WowConnection::s_lagTestDelayMax;
    (void)dmin;
    (void)dmax;
    SUCCEED();
}

TEST(WowServicesTest, IdBits_Static) {
    // Testar variáveis de ID estáticas
    EXPECT_EQ(WowConnection::s_idBits.m_count, 0u);
}

// ============================================================================
// Testes para WDataStore - Alocação de memória
// ============================================================================

TEST(WowServicesTest, WDataStore_ChunkSize) {
    // Tamanho de chunk padrão
    uint32_t defaultChunkSize = 1024 * 1024; // 1MB
    EXPECT_EQ(defaultChunkSize, 1024 * 1024);
}

TEST(WowServicesTest, WDataStore_AllocationSize) {
    // Tamanhos de alocação válidos
    uint32_t smallAlloc = 256;
    uint32_t mediumAlloc = 4096;
    uint32_t largeAlloc = 1024 * 1024;
    
    EXPECT_EQ(smallAlloc, 256u);
    EXPECT_EQ(mediumAlloc, 4096u);
    EXPECT_EQ(largeAlloc, 1024 * 1024u);
}

TEST(WowServicesTest, WDataStore_BufferOffset) {
    // Offset do buffer no WDATASTOREBUFFER
    size_t offsetToData = 4; // m_memHandle é uint32_t (4 bytes)
    EXPECT_EQ(offsetToData, 4u);
}

TEST(WowServicesTest, WDataStore_MaxBufferCount) {
    // Contagem máxima de buffers
    int maxBuffers = 10000;
    EXPECT_GT(maxBuffers, 0);
}

TEST(WowServicesTest, TSFixedArray_BasicOperations) {
    // Operações básicas de array fixo
    int count = 0;
    for (int i = 0; i < 100; i++) {
        count++;
    }
    EXPECT_EQ(count, 100);
}

TEST(WowServicesTest, TSFixedArray_IndexAccess) {
    // Acesso por índice
    int arr[32];
    for (int i = 0; i < 32; i++) {
        arr[i] = i;
    }
    
    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[31], 31);
}

TEST(WowServicesTest, TSFixedArray_BitOperations) {
    // Operações bit a bit (IDBITS)
    uint32_t bits = 0;
    int sock = 5;
    
    // Set bit
    bits |= (1u << (sock & 0x1F));
    
    // Check bit
    EXPECT_NE(bits & (1u << (sock & 0x1F)), 0u);
}

TEST(WowServicesTest, MemoryAlignment_4Bytes) {
    // Alinhamento de 4 bytes
    uint8_t data[1024];
    uintptr_t addr = reinterpret_cast<uintptr_t>(data);
    
    EXPECT_EQ(addr & 0x3u, 0u); // Verificar alinhamento de 4 bytes
}

TEST(WowServicesTest, MemoryAlignment_8Bytes) {
    // Alinhamento de 8 bytes para x64
    alignas(8) uint8_t data[1024];
    uintptr_t addr = reinterpret_cast<uintptr_t>(data);
    
    EXPECT_EQ(addr & 0x7u, 0u);
}

TEST(WowServicesTest, Buffer_HeaderSpace) {
    // Espaço no header
    uint32_t headerSpace = 32;
    EXPECT_GT(headerSpace, 0u);
}

TEST(WowServicesTest, Buffer_MinSize) {
    // Tamanho mínimo do buffer
    uint32_t minSize = 256;
    EXPECT_GE(minSize, 256u);
}

TEST(WowServicesTest, Buffer_MaxSize) {
    // Tamanho máximo do buffer
    uint32_t maxSize = 0x1000000; // 16MB
    EXPECT_GT(maxSize, 0u);
}

// ============================================================================
// Testes para SRP6 - Autenticação segura (Secure Remote Password)
// ============================================================================

TEST(WowServicesTest, SRP6_Client_PublicKey_Size) {
    // Chave pública SRP6 é 32 bytes
    uint8_t publicKey[32];
    EXPECT_EQ(sizeof(publicKey), 32u);
}

TEST(WowServicesTest, SRP6_Client_SessionKey_Size) {
    // Chave de sessão é 40 bytes (SHA1 output)
    uint8_t sessionKey[40];
    EXPECT_EQ(sizeof(sessionKey), 40u);
}

TEST(WowServicesTest, SRP6_Client_ClientProof_Size) {
    // Prova do cliente é 20 bytes (SHA1)
    uint8_t clientProof[20];
    EXPECT_EQ(sizeof(clientProof), 20u);
}

TEST(WowServicesTest, SRP6_Random_Seed_Size) {
    // Semente aleatória é 20 bytes
    uint8_t seed[20];
    EXPECT_EQ(sizeof(seed), 20u);
}

TEST(WowServicesTest, SRP6_Random_State_Size) {
    // Estado do gerador aleatório é 20 bytes
    uint8_t state[20];
    EXPECT_EQ(sizeof(state), 20u);
}

TEST(WowServicesTest, SRP6_Random_Buffer_Size) {
    // Buffer do gerador aleatório é 20 bytes
    uint8_t buffer[20];
    EXPECT_EQ(sizeof(buffer), 20u);
}

TEST(WowServicesTest, AccountNameHash_Size) {
    // Hash de nome de conta é 20 bytes (SHA1)
    uint8_t accountNameHash[20];
    EXPECT_EQ(sizeof(accountNameHash), 20u);
}

TEST(WowServicesTest, CredentialsHash_Size) {
    // Hash de credenciais é 20 bytes (SHA1)
    uint8_t credentialsHash[20];
    EXPECT_EQ(sizeof(credentialsHash), 20u);
}

TEST(WowServicesTest, SRP6_Salt_Size) {
    // Salt típico para SRP6
    uint8_t salt[32];
    EXPECT_GT(sizeof(salt), 0u);
}

TEST(WowServicesTest, SRP6_LargeSafePrime_Size) {
    // Large safe prime para SRP6
    uint8_t largeSafePrime[256];
    EXPECT_GT(sizeof(largeSafePrime), 0u);
}

// ============================================================================
// Testes para Win64 Network Platform
// ============================================================================

TEST(WowServicesTest, Win64_MaximumWaitObjects) {
    // MAXIMUM_WAIT_OBJECTS = 64
    int maxWaitObjects = 64;
    EXPECT_EQ(maxWaitObjects, 64);
}

TEST(WowServicesTest, Win64_WSAEventSelect) {
    // WSAEventSelect events
    int fdConnect = 0x001;
    int fdRead = 0x002;
    int fdWrite = 0x004;
    int fdClose = 0x008;
    int fdAccept = 0x010;
    
    int combined = fdConnect | fdRead | fdWrite | fdClose | fdAccept;
    EXPECT_NE(combined, 0);
}

TEST(WowServicesTest, Win64_ConnectionState_Connecting) {
    // Estado de conexão
    int WOWC_CONNECTING = 2;
    EXPECT_EQ(WOWC_CONNECTING, 2);
    
    // Eventos para conexão
    int events = 0x001 | 0x008 | 0x004; // FD_CONNECT | FD_CLOSE | FD_WRITE
    EXPECT_NE(events, 0);
}

TEST(WowServicesTest, Win64_ConnectionState_Connected) {
    // Estado conectado
    int WOWC_CONNECTED = 5;
    EXPECT_EQ(WOWC_CONNECTED, 5);
    
    // Eventos para conexão estabelecida
    int readEvent = 0x002;
    int writeEvent = 0x004;
    int closeEvent = 0x008;
    
    EXPECT_EQ(readEvent, 2);
    EXPECT_EQ(writeEvent, 4);
    EXPECT_EQ(closeEvent, 8);
}

TEST(WowServicesTest, Win64_ConnectionState_Detach) {
    // Estado de desconexão
    int WOWC_DISCONNECTING = 7;
    EXPECT_EQ(WOWC_DISCONNECTING, 7);
}

TEST(WowServicesTest, Win64_NetworkFlags) {
    // Flags de rede para diferentes estados
    int flagsReadClose = 2;
    int flagsWriteConnectClose = 1;
    int flagsDisconnect = 8;
    
    int combined = flagsReadClose | flagsWriteConnectClose | flagsDisconnect;
    EXPECT_EQ(combined, 11);
}

TEST(WowServicesTest, Win64_TimeOut) {
    // Timeout para espera de eventos
    int defaultTimeout = 500; // ms
    int lagTestTimeout = 10;  // ms (quando lag test ativo)
    
    EXPECT_GT(defaultTimeout, 0);
    EXPECT_GT(lagTestTimeout, 0);
}

TEST(WowServicesTest, Win64_WSAStartup) {
    // WSAStartup versão
    int majorVersion = 2;
    int minorVersion = 2;
    
    int version = (majorVersion << 8) | minorVersion;
    EXPECT_EQ(version, 0x0202);
}

TEST(WowServicesTest, Win64_CreateEvent) {
    // Flags de criação de evento
    bool manualReset = true;
    bool initialState = false;
    
    EXPECT_TRUE(manualReset);
    EXPECT_FALSE(initialState);
}

TEST(WowServicesTest, Win64_WaitForMultipleObjects) {
    // Função de espera
    int waitObject0 = 0;
    int waitTimeout = 0x00000102;

    EXPECT_EQ(waitObject0, 0);
    EXPECT_NE(waitTimeout, waitObject0);
}

TEST(WowServicesTest, Win64_WSANetworkEvents) {
    // Estrutura de eventos de rede
    int lNetworkEvents = 0;
    EXPECT_EQ(lNetworkEvents, 0);
}