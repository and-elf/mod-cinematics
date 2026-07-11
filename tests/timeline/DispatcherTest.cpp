#include "commands/Dispatcher.h"
#include "fakes/FakeControllers.h"
#include <gtest/gtest.h>

using namespace Cinematics;
using namespace Cinematics::Test;

class DispatcherTest : public ::testing::Test
{
protected:
    FakeActorController actors;
    FakeCameraController camera;
    FakeStagePresenter stage;
    CommandDispatcher dispatcher{actors, camera, stage};
};

TEST_F(DispatcherTest, SpawnRoutesToActorPort)
{
    dispatcher.Dispatch(SpawnActor{"dk1", 990100, {1.0f, 2.0f, 3.0f, 0.0f}});
    ASSERT_EQ(actors.spawns.size(), 1u);
    EXPECT_EQ(actors.spawns[0].id, "dk1");
    EXPECT_EQ(actors.spawns[0].entry, 990100u);
    EXPECT_FLOAT_EQ(actors.spawns[0].at.y, 2.0f);
}

TEST_F(DispatcherTest, FaceTargetVsFacePosition)
{
    dispatcher.Dispatch(FaceActor{"dk1", ActorId{"dk2"}, std::nullopt});
    dispatcher.Dispatch(FaceActor{"dk1", std::nullopt, Position{5, 5, 0, 0}});
    ASSERT_EQ(actors.log.size(), 2u);
    EXPECT_EQ(actors.log[0], "facetgt:dk1>dk2");
    EXPECT_EQ(actors.log[1], "facepos:dk1");
}

TEST_F(DispatcherTest, CameraFollowRoutesToCameraPort)
{
    dispatcher.Dispatch(CameraFollow{"dk1", 4.0f, 0.0f, 2.0f, 0.2f});
    ASSERT_EQ(camera.follows.size(), 1u);
    EXPECT_EQ(camera.follows[0].target, "dk1");
    EXPECT_FLOAT_EQ(camera.follows[0].distance, 4.0f);
    EXPECT_FLOAT_EQ(camera.follows[0].smoothing, 0.2f);
}

TEST_F(DispatcherTest, BindAndRelease)
{
    dispatcher.Dispatch(CameraBind{});
    dispatcher.Dispatch(CameraRelease{});
    EXPECT_EQ(camera.binds, 1);
    EXPECT_EQ(camera.releases, 1);
}

TEST_F(DispatcherTest, DialogueRoutesToStage)
{
    dispatcher.Dispatch(Dialogue{ActorId{"dk1"}, "Only death can stop us.", 3000});
    dispatcher.Dispatch(Dialogue{std::nullopt, "Icecrown.", 2000});
    ASSERT_EQ(stage.lines.size(), 2u);
    EXPECT_EQ(stage.lines[0], "dk1: Only death can stop us.");
    EXPECT_EQ(stage.lines[1], "narrator: Icecrown.");
}
