#include <gtest/gtest.h>
#include <cstring>
#include "WoW/Common/WowTime.h"

// ============================================================================
// Testes reais para WowTime - codificacao/decodificacao e aritmetica de tempo.
// Substituem testes tautologicos que so validavam constantes do proprio teste.
// ============================================================================

TEST(WowTimeTest, SetHourAndMinutesRejectsInvalid) {
    WowTime time;

    EXPECT_FALSE(time.SetHourAndMinutes(24u, 0u));
    EXPECT_FALSE(time.SetHourAndMinutes(0u, 60u));
    EXPECT_TRUE(time.SetHourAndMinutes(13u, 45u));
    EXPECT_EQ(time.GetHourAndMinutes(), 13 * 60 + 45);
}

TEST(WowTimeTest, AddMinutesWrapsDay) {
    WowTime time;
    ASSERT_TRUE(time.SetHourAndMinutes(23u, 30u));

    time.AddMinutes(45);

    EXPECT_EQ(time.m_hour, 0);
    EXPECT_EQ(time.m_minute, 15);
}

TEST(WowTimeTest, AddMinutesNegativeGoesBackADay) {
    WowTime time;
    ASSERT_TRUE(time.SetHourAndMinutes(0u, 10u));

    time.AddMinutes(-20);

    EXPECT_EQ(time.m_hour, 23);
    EXPECT_EQ(time.m_minute, 50);
}

TEST(WowTimeTest, SetDateValidatesRange) {
    WowTime time;

    EXPECT_FALSE(time.SetDate(12u, 1u, 2010u));
    EXPECT_FALSE(time.SetDate(1u, 32u, 2010u));
    EXPECT_TRUE(time.SetDate(5u, 21u, 2010u));
    EXPECT_EQ(time.m_year, 10);
    EXPECT_EQ(time.m_month, 5u);
    EXPECT_EQ(time.m_monthDay, 21u);
}

TEST(WowTimeTest, EncodeDecodeRoundTrip) {
    WowTime original;
    ASSERT_TRUE(original.SetDate(5u, 21u, 2010u));
    ASSERT_TRUE(original.SetHourAndMinutes(14u, 33u));

    uint32_t packed = 0;
    WowTime::WowEncodeTime(packed, &original);

    WowTime decoded;
    WowTime::WowDecodeTime(packed, &decoded);

    EXPECT_EQ(decoded.m_year, original.m_year);
    EXPECT_EQ(decoded.m_month, original.m_month);
    EXPECT_EQ(decoded.m_monthDay, original.m_monthDay);
    EXPECT_EQ(decoded.m_hour, original.m_hour);
    EXPECT_EQ(decoded.m_minute, original.m_minute);
}
