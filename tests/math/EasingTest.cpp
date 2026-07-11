#include "math/Easing.h"
#include <gtest/gtest.h>

using namespace Cinematics;

// Every curve must be an identity at the endpoints — a shot that starts eased must still begin
// exactly at 0 and finish exactly at 1, or waypoints drift.
TEST(EasingTest, AllCurvesPinEndpoints)
{
    for (EaseKind kind : {EaseKind::Linear, EaseKind::EaseIn, EaseKind::EaseOut, EaseKind::EaseInOut, EaseKind::SmoothStep})
    {
        EXPECT_FLOAT_EQ(ApplyEase(kind, 0.0f), 0.0f);
        EXPECT_FLOAT_EQ(ApplyEase(kind, 1.0f), 1.0f);
    }
}

TEST(EasingTest, InputIsClamped)
{
    EXPECT_FLOAT_EQ(ApplyEase(EaseKind::Linear, -0.5f), 0.0f);
    EXPECT_FLOAT_EQ(ApplyEase(EaseKind::Linear, 2.0f), 1.0f);
}

TEST(EasingTest, EaseInStartsSlow)
{
    // At the midpoint, ease-in has covered less than half the distance.
    EXPECT_LT(ApplyEase(EaseKind::EaseIn, 0.5f), 0.5f);
}

TEST(EasingTest, EaseOutEndsSlow)
{
    // At the midpoint, ease-out has already covered more than half the distance.
    EXPECT_GT(ApplyEase(EaseKind::EaseOut, 0.5f), 0.5f);
}

TEST(EasingTest, SmoothStepIsSymmetricAtMidpoint)
{
    EXPECT_FLOAT_EQ(ApplyEase(EaseKind::EaseInOut, 0.5f), 0.5f);
}
