#include "scene/SceneBuilder.h"
#include <algorithm>
#include <utility>

namespace Cinematics
{
    SceneBuilder::SceneBuilder(std::string name)
        : _name(std::move(name))
    {
    }

    SceneBuilder& SceneBuilder::At(uint64_t atMs, Command command)
    {
        _commands.push_back(TimedCommand{atMs, std::move(command)});
        return *this;
    }

    SceneBuilder& SceneBuilder::Then(Command command)
    {
        return At(0, std::move(command));
    }

    SceneBuilder& SceneBuilder::WithDuration(uint64_t durationMs)
    {
        _duration = durationMs;
        _durationExplicit = true;
        return *this;
    }

    Scene SceneBuilder::Build() const
    {
        Scene scene;
        scene.name = _name;
        scene.timeline = _commands;

        // Stable sort keeps the authored order for commands sharing a timestamp — important because
        // e.g. SpawnActor then FaceActor at t=0 must execute in that order.
        std::stable_sort(scene.timeline.begin(), scene.timeline.end(),
            [](TimedCommand const& a, TimedCommand const& b)
            {
                return a.atMs < b.atMs;
            });

        if (_durationExplicit)
        {
            scene.durationMs = _duration;
        }
        else if (!scene.timeline.empty())
        {
            scene.durationMs = scene.timeline.back().atMs;
        }

        return scene;
    }
}
