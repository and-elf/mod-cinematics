#include "scene/SceneBuilder.h"
#include "scene/SceneRecorder.h"
#include <gtest/gtest.h>

using namespace Cinematics;

TEST(SceneBuilderTest, SortsByTimestampStably)
{
    Scene scene = SceneBuilder("demo")
        .At(300, DespawnActor{"c"})
        .At(0, SpawnActor{"a", 1, {}})
        .At(0, FaceActor{"a", ActorId{"b"}, std::nullopt}) // same t as spawn: must stay after it
        .At(100, DespawnActor{"b"})
        .Build();

    ASSERT_EQ(scene.timeline.size(), 4u);
    EXPECT_EQ(scene.timeline[0].atMs, 0u);
    EXPECT_TRUE(std::holds_alternative<SpawnActor>(scene.timeline[0].command));
    EXPECT_TRUE(std::holds_alternative<FaceActor>(scene.timeline[1].command)); // stable tie-break
    EXPECT_EQ(scene.timeline[2].atMs, 100u);
    EXPECT_EQ(scene.timeline[3].atMs, 300u);
}

TEST(SceneBuilderTest, DurationDefaultsToLastCommand)
{
    Scene scene = SceneBuilder("demo").At(0, CameraBind{}).At(5000, CameraRelease{}).Build();
    EXPECT_EQ(scene.durationMs, 5000u);
}

TEST(SceneBuilderTest, ExplicitDurationWins)
{
    Scene scene = SceneBuilder("demo").At(5000, CameraRelease{}).WithDuration(8000).Build();
    EXPECT_EQ(scene.durationMs, 8000u);
}

// The live-authoring -> replay bridge: commands issued at wall-clock times become a scene whose
// first command sits at t=0, so `.cinema take` replays exactly what the director performed.
TEST(SceneRecorderTest, StampsRelativeToStart)
{
    SceneRecorder rec;
    rec.Start(10000);
    rec.Capture(10000, CameraBind{});
    rec.Capture(11500, CameraFollow{"dk1", 4, 0, 2, 0.2f});
    rec.Capture(14000, CameraRelease{});

    Scene scene = rec.Snapshot("take1");
    ASSERT_EQ(scene.timeline.size(), 3u);
    EXPECT_EQ(scene.timeline[0].atMs, 0u);
    EXPECT_EQ(scene.timeline[1].atMs, 1500u);
    EXPECT_EQ(scene.timeline[2].atMs, 4000u);
    EXPECT_EQ(scene.name, "take1");
    EXPECT_EQ(scene.durationMs, 4000u);
}

TEST(SceneRecorderTest, IgnoresCaptureWhenNotRecording)
{
    SceneRecorder rec;
    rec.Capture(10000, CameraBind{});
    EXPECT_TRUE(rec.Snapshot().timeline.empty());
}
