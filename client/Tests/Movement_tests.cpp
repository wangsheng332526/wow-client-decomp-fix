#include <gtest/gtest.h>
#include <cstring>
#include "Engine/Source/Base/CDataStore.h"
#include "Engine/Source/Tempest/C3Vector.h"
#include "WoW/Source/Object/CMoveSpline.h"

// ============================================================================
// Testes reais para Movement - C3Vector e CMoveSpline.
// Substituem testes tautologicos que so repetiam constantes do proprio teste.
// ============================================================================

TEST(MoveSplineTest, VectorSquaredMagnitude) {
    C3Vector vector(3.0f, 4.0f, 0.0f);

    EXPECT_FLOAT_EQ(vector.SquaredMag(), 25.0f);
}

TEST(MoveSplineTest, ReadsVectorFromMessage) {
    CDataStore msg;
    msg.Put(1.5f);
    msg.Put(-2.25f);
    msg.Put(3.75f);
    msg.Finalize();

    C3Vector vector;
    msg >> vector;

    EXPECT_FLOAT_EQ(vector.x, 1.5f);
    EXPECT_FLOAT_EQ(vector.y, -2.25f);
    EXPECT_FLOAT_EQ(vector.z, 3.75f);
}

TEST(MoveSplineTest, CopyFromCopiesState) {
    CMoveSpline source;
    source.m_duration = 1500;
    source.m_timePassed = 250;
    source.m_id = 7;
    source.m_finalDestination = C3Vector(10.0f, 20.0f, 30.0f);

    CMoveSpline target;
    target.CopyFrom(source);

    EXPECT_EQ(target.m_duration, 1500u);
    EXPECT_EQ(target.m_timePassed, 250u);
    EXPECT_EQ(target.m_id, 7u);
    EXPECT_FLOAT_EQ(target.m_finalDestination.x, 10.0f);
    EXPECT_FLOAT_EQ(target.m_finalDestination.y, 20.0f);
    EXPECT_FLOAT_EQ(target.m_finalDestination.z, 30.0f);
}
