#include "commands/Dispatcher.h"
#include "ports/IActorController.h"
#include "ports/ICameraController.h"
#include "ports/IStagePresenter.h"

namespace Cinematics
{
    CommandDispatcher::CommandDispatcher(IActorController& actors, ICameraController& camera, IStagePresenter& stage)
        : _actors(actors), _camera(camera), _stage(stage)
    {
    }

    void CommandDispatcher::Dispatch(Command const& command) const
    {
        std::visit([this](auto const& c)
        {
            using T = std::decay_t<decltype(c)>;

            if constexpr (std::is_same_v<T, SpawnActor>)
            {
                _actors.Spawn(c.id, c.creatureEntry, c.at);
            }
            else if constexpr (std::is_same_v<T, DespawnActor>)
            {
                _actors.Despawn(c.id);
            }
            else if constexpr (std::is_same_v<T, MoveActor>)
            {
                _actors.Move(c.id, c.path, c.speedRate, c.run);
            }
            else if constexpr (std::is_same_v<T, FaceActor>)
            {
                if (c.target.has_value())
                {
                    _actors.FaceTarget(c.id, *c.target);
                }
                else if (c.point.has_value())
                {
                    _actors.FacePosition(c.id, *c.point);
                }
            }
            else if constexpr (std::is_same_v<T, ActorEmote>)
            {
                _actors.Emote(c.id, c.emoteId, c.loop);
            }
            else if constexpr (std::is_same_v<T, ActorSetSpeed>)
            {
                _actors.SetSpeed(c.id, c.speedRate);
            }
            else if constexpr (std::is_same_v<T, CameraBind>)
            {
                _camera.Bind();
            }
            else if constexpr (std::is_same_v<T, CameraRelease>)
            {
                _camera.Release();
            }
            else if constexpr (std::is_same_v<T, CameraDollyTo>)
            {
                _camera.DollyTo(c.to, c.durationMs, c.ease);
            }
            else if constexpr (std::is_same_v<T, CameraSpline>)
            {
                _camera.Spline(c.points, c.durationMs, c.ease, c.focus);
            }
            else if constexpr (std::is_same_v<T, CameraFollow>)
            {
                _camera.Follow(c.target, c.distance, c.angle, c.height, c.smoothing);
            }
            else if constexpr (std::is_same_v<T, Dialogue>)
            {
                _stage.Say(c.speaker, c.text, c.durationMs);
            }
        }, command);
    }
}
