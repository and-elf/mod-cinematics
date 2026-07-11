#include "math/Spline.h"
#include <gtest/gtest.h>

using namespace Cinematics;

TEST(SplineTest, EmptyReturnsOrigin)
{
    Position p = SampleCatmullRom({}, 0.5f);
    EXPECT_FLOAT_EQ(p.x, 0.0f);
    EXPECT_FLOAT_EQ(p.y, 0.0f);
}

TEST(SplineTest, SinglePointIsConstant)
{
    std::vector<Position> pts{{10.0f, 20.0f, 30.0f, 0.0f}};
    Position p = SampleCatmullRom(pts, 0.7f);
    EXPECT_FLOAT_EQ(p.x, 10.0f);
    EXPECT_FLOAT_EQ(p.y, 20.0f);
    EXPECT_FLOAT_EQ(p.z, 30.0f);
}

// The defining property of Catmull-Rom vs. Bezier: the curve passes exactly through every control
// point. A director placing waypoints must get the camera at those waypoints.
TEST(SplineTest, PassesThroughControlPoints)
{
    std::vector<Position> pts{
        {0.0f, 0.0f, 0.0f, 0.0f},
        {10.0f, 0.0f, 0.0f, 0.0f},
        {10.0f, 10.0f, 0.0f, 0.0f}
    };

    Position start = SampleCatmullRom(pts, 0.0f);
    EXPECT_NEAR(start.x, 0.0f, 1e-4);
    EXPECT_NEAR(start.y, 0.0f, 1e-4);

    Position mid = SampleCatmullRom(pts, 0.5f);
    EXPECT_NEAR(mid.x, 10.0f, 1e-4);
    EXPECT_NEAR(mid.y, 0.0f, 1e-4);

    Position end = SampleCatmullRom(pts, 1.0f);
    EXPECT_NEAR(end.x, 10.0f, 1e-4);
    EXPECT_NEAR(end.y, 10.0f, 1e-4);
}

TEST(SplineTest, TwoPointsLerpAtMidpoint)
{
    std::vector<Position> pts{{0.0f, 0.0f, 0.0f, 0.0f}, {8.0f, 4.0f, 2.0f, 0.0f}};
    Position mid = SampleCatmullRom(pts, 0.5f);
    EXPECT_NEAR(mid.x, 4.0f, 1e-4);
    EXPECT_NEAR(mid.y, 2.0f, 1e-4);
    EXPECT_NEAR(mid.z, 1.0f, 1e-4);
}

TEST(SplineTest, LookingAtFacesFocus)
{
    std::vector<Position> pts{{0.0f, 0.0f, 0.0f, 0.0f}, {10.0f, 0.0f, 0.0f, 0.0f}};
    Position focus{5.0f, 5.0f, 0.0f, 0.0f};
    Position p = SampleCatmullRomLookingAt(pts, 0.0f, focus);
    // From origin, facing (5,5) is 45 degrees == pi/4.
    EXPECT_NEAR(p.o, 0.7853982f, 1e-4);
}
