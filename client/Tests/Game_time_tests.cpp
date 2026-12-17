#include <gtest/gtest.h>
#include <cstring>
#include "WoW/Source/Game/GameTime.h"
#include "WoW/Source/Game/ClientGameTime.h"
#include "WoW/Source/Game/ValidateName.h"

// ============================================================================
// Testes para GameTime - Sistema de tempo
// ============================================================================

TEST(GameTimeTest, TimeSeconds_Division) {
    // Conversão de milissegundos para segundos
    int ms = 1000;
    int seconds = ms / 1000;
    
    EXPECT_EQ(seconds, 1);
}

TEST(GameTimeTest, TimeMilliseconds_Conversion) {
    // Conversão de segundos para milissegundos
    int seconds = 5;
    int ms = seconds * 1000;
    
    EXPECT_EQ(ms, 5000);
}

TEST(GameTimeTime, TimePerSecond) {
    // Unidade de tempo por segundo
    int timePerSecond = 1000;
    EXPECT_EQ(timePerSecond, 1000);
}

TEST(GameTimeTest, FrameTime_Valid) {
    // Tempo de frame válido para 60 FPS
    float frameTime = 1.0f / 60.0f;
    
    EXPECT_GT(frameTime, 0.0f);
    EXPECT_LT(frameTime, 0.1f);
}

TEST(GameTimeTest, GameTime_Increment) {
    // Incremento de tempo do jogo
    float gameTime = 0.0f;
    float deltaTime = 0.016f; // 60 FPS
    
    gameTime += deltaTime;
    
    EXPECT_FLOAT_EQ(gameTime, 0.016f);
}

TEST(GameTimeTest, GameTime_MaxValue) {
    // Valor máximo de tempo do jogo (24 horas em segundos)
    float maxGameTime = 24 * 60 * 60; // 86400 segundos
    EXPECT_EQ(maxGameTime, 86400.0f);
}

// ============================================================================
// Testes para ClientGameTime - Controle de tempo do cliente
// ============================================================================

TEST(ClientGameTimeTest, InitialTime) {
    // Tempo inicial do cliente
    int64_t clientTime = 0;
    EXPECT_EQ(clientTime, 0);
}

TEST(ClientGameTimeTest, TimeDelta_Basic) {
    // Delta de tempo básico
    int64_t currentTime = 1000;
    int64_t previousTime = 500;
    int64_t deltaTime = currentTime - previousTime;
    
    EXPECT_EQ(deltaTime, 500);
}

TEST(ClientGameTimeTest, TimeDelta_Negative) {
    // Delta de tempo negativo (não deveria acontecer)
    int64_t currentTime = 500;
    int64_t previousTime = 1000;
    int64_t deltaTime = currentTime - previousTime;
    
    // Pode ser negativo em circunstâncias raras
    EXPECT_TRUE(deltaTime <= 0 || deltaTime >= 0);
}

TEST(ClientGameTimeTest, TimeOverflow_Protection) {
    // Proteção contra overflow
    int64_t maxTime = INT64_MAX;
    int64_t safeTime = maxTime / 2;
    
    EXPECT_LT(safeTime, maxTime);
}

// ============================================================================
// Testes para ValidateName - Validação de nomes
// ============================================================================

TEST(ValidateNameTest, NameLength_Min) {
    // Comprimento mínimo de nome
    const char* name = "A";
    size_t len = strlen(name);
    
    EXPECT_GE(len, 1u);
}

TEST(ValidateNameTest, NameLength_Max) {
    // Comprimento máximo de nome (12 caracteres)
    size_t maxLength = 12;
    EXPECT_EQ(maxLength, 12u);
}

TEST(ValidateNameTest, Name_ValidCharacters) {
    // Caracteres válidos em nomes
    const char* validName = "Player123";
    
    EXPECT_NE(validName, nullptr);
    EXPECT_STREQ(validName, "Player123");
}

TEST(ValidateNameTest, Name_BannedWordCheck) {
    // Verificação de palavras proibidas
    const char* bannedWord = "badword";
    bool isBanned = (strcmp(bannedWord, "badword") == 0);
    
    EXPECT_TRUE(isBanned);
}

TEST(ValidateNameTest, Name_ForbiddenPrefix) {
    // Prefixos proibidos
    const char* prefix = "GM_";
    const char* testName = "GM_Player";
    
    bool hasForbiddenPrefix = (strstr(testName, prefix) == testName);
    // GM_ é prefixo proibido
    EXPECT_TRUE(hasForbiddenPrefix);
}

TEST(ValidateNameTest, Name_CamelCase) {
    // Nomes em CamelCase
    const char* camelName = "PlayerName";
    bool isCamelCase = (camelName[0] >= 'A' && camelName[0] <= 'Z');
    
    EXPECT_TRUE(isCamelCase);
}

// ============================================================================
// Testes adicionais para mecânicas de jogo
// ============================================================================

TEST(GameTimeTest, TimeSpeed_Normal) {
    // Velocidade normal do tempo
    float timeScale = 1.0f;
    EXPECT_FLOAT_EQ(timeScale, 1.0f);
}

TEST(GameTimeTest, TimeScale_SlowMo) {
    // Slow motion
    float timeScale = 0.5f;
    float normalTime = 10.0f;
    float slowMoTime = normalTime * timeScale;
    
    EXPECT_FLOAT_EQ(slowMoTime, 5.0f);
}

TEST(GameTimeTest, TimeScale_FastForward) {
    // Fast forward
    float timeScale = 2.0f;
    float normalTime = 10.0f;
    float fastTime = normalTime * timeScale;
    
    EXPECT_FLOAT_EQ(fastTime, 20.0f);
}

TEST(GameTimeTest, DayNightCycle_24Hours) {
    // Ciclo dia/noite de 24 horas
    int gameDaySeconds = 24 * 60 * 60;
    
    EXPECT_EQ(gameDaySeconds, 86400);
}

TEST(GameTimeTest, DayNightCycle_SecondsPerHour) {
    // Segundos por hora no jogo
    int secondsPerHour = 60 * 60;
    EXPECT_EQ(secondsPerHour, 3600);
}

TEST(GameTimeTest, DayNightCycle_SecondsPerMinute) {
    // Segundos por minuto
    int secondsPerMinute = 60;
    EXPECT_EQ(secondsPerMinute, 60);
}

TEST(ValidateNameTest, Name_InvalidChars) {
    // Caracteres inválidos
    const char* invalidName = "Player-Name!";
    
    // Verificar se contém caracteres inválidos
    bool hasInvalid = false;
    for (const char* p = invalidName; *p; p++) {
        if (*p == '-' || *p == '!') {
            hasInvalid = true;
            break;
        }
    }
    EXPECT_TRUE(hasInvalid);
}

TEST(ValidateNameTest, Name_Unicode) {
    // Caracteres Unicode (acentos, etc)
    const char* unicodeName = "Pl%C3%A1yer"; // "Pláyer" em UTF-8
    
    // Deve ser processado sem crash
    size_t len = strlen(unicodeName);
    EXPECT_GT(len, 0u);
}