#include "runtime/CinematicRuntime.h"
#include "commands/Dispatcher.h"
#include "scene/SceneBuilder.h"
#include "fakes/FakeClock.h"
#include "fakes/FakeControllers.h"
#include <gtest/gtest.h>

using namespace Cinematics;
using namespace Cinematics::Test;

// The headline test: an entire cinematic played forward with no server. We build a scene, advance
// a fake clock, and assert the fake controllers received exactly the right calls at the right
// times. This is the "unit-test your choreography" payoff of the pure-core design.
class RuntimeTest : public ::testing::Test
{
protected:
    FakeClock clock;
    FakeActorController actors;
    FakeCameraController camera;
    FakeStagePresenter stage;
    CommandDispatcher dispatcher{actors, camera, stage};
    CinematicRuntime runtime{clock, dispatcher};

    Scene demoScene()
    {
        return SceneBuilder("icecrown_ad")
            .At(0, SpawnActor{"dk1", 990100, {100.0f, 200.0f, 50.0f, 0.0f}})
            .At(0, CameraBind{})
            .At(2000, CameraFollow{"dk1", 5.0f, 0.0f, 2.0f, 0.2f})
            .At(3000, MoveActor{"dk1", {{120.0f, 200.0f, 50.0f, 0.0f}}, 1.0f, false})
            .At(6000, Dialogue{ActorId{"dk1"}, "Only death can stop us.", 3000})
            .At(10000, CameraRelease{})
            .Build();
    }
};

TEST_F(RuntimeTest, FiresCommandsAsTheClockAdvances)
{
    clock.Set(50000); // arbitrary epoch; Play() captures it as t=0
    runtime.Play(demoScene());

    // t=0 beats fire on the first update.
    clock.Set(50000);
    EXPECT_EQ(runtime.Update(), 2u); // SpawnActor + CameraBind
    EXPECT_EQ(actors.spawns.size(), 1u);
    EXPECT_EQ(camera.binds, 1);

    // Nothing new before t=2000.
    clock.Set(51000);
    EXPECT_EQ(runtime.Update(), 0u);

    // t=2000 -> follow.
    clock.Set(52000);
    EXPECT_EQ(runtime.Update(), 1u);
    ASSERT_EQ(camera.follows.size(), 1u);
    EXPECT_EQ(camera.follows[0].target, "dk1");

    EXPECT_TRUE(runtime.IsPlaying());
}

TEST_F(RuntimeTest, PlaysToCompletion)
{
    clock.Set(0);
    runtime.Play(demoScene());
    clock.Set(100000); // jump past the end in one tick
    runtime.Update();
    EXPECT_FALSE(runtime.IsPlaying());
    EXPECT_EQ(camera.releases, 1);
    EXPECT_EQ(stage.lines.size(), 1u);
}

TEST_F(RuntimeTest, StopHaltsPlayback)
{
    clock.Set(0);
    runtime.Play(demoScene());
    runtime.Update(); // fire t=0
    runtime.Stop();
    clock.Set(100000);
    EXPECT_EQ(runtime.Update(), 0u);
    EXPECT_EQ(camera.releases, 0); // release at t=10000 never fired
}
