#include "math/FollowSmoothing.h"
#include <gtest/gtest.h>

using namespace Cinematics;

TEST(FollowSmoothingTest, FirstStepSnapsToTarget)
{
    FollowSmoother s(0.5f);
    Position p = s.Step({10.0f, 0.0f, 0.0f, 0.0f}, 16.0f);
    // No prior position => no swoop-in from the origin.
    EXPECT_FLOAT_EQ(p.x, 10.0f);
}

TEST(FollowSmoothingTest, ZeroSmoothingIsRigid)
{
    FollowSmoother s(0.0f);
    s.Snap({0.0f, 0.0f, 0.0f, 0.0f});
    Position p = s.Step({10.0f, 0.0f, 0.0f, 0.0f}, 16.0f);
    EXPECT_FLOAT_EQ(p.x, 10.0f);
}

TEST(FollowSmoothingTest, LagsBehindTarget)
{
    FollowSmoother s(0.5f);
    s.Snap({0.0f, 0.0f, 0.0f, 0.0f});
    Position p = s.Step({100.0f, 0.0f, 0.0f, 0.0f}, 100.0f);
    // Heavy smoothing => the camera has NOT reached the target in one step, but has moved toward it.
    EXPECT_GT(p.x, 0.0f);
    EXPECT_LT(p.x, 100.0f);
}

// Frame-rate independence: one big step must land at (approximately) the same place as several
// small steps covering the same wall time. Otherwise a laggy tick changes the shot.
TEST(FollowSmoothingTest, FrameRateIndependent)
{
    FollowSmoother big(0.5f);
    big.Snap({0.0f, 0.0f, 0.0f, 0.0f});
    Position pBig = big.Step({100.0f, 0.0f, 0.0f, 0.0f}, 100.0f);

    FollowSmoother small(0.5f);
    small.Snap({0.0f, 0.0f, 0.0f, 0.0f});
    Position pSmall{};
    for (int i = 0; i < 10; ++i)
    {
        pSmall = small.Step({100.0f, 0.0f, 0.0f, 0.0f}, 10.0f);
    }

    EXPECT_NEAR(pBig.x, pSmall.x, 0.5f);
}
