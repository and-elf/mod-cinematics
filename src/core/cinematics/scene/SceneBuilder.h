#ifndef MOD_CINEMATICS_CORE_SCENE_SCENEBUILDER_H
#define MOD_CINEMATICS_CORE_SCENE_SCENEBUILDER_H

#include "scene/Scene.h"

namespace Cinematics
{
    // Fluent, ordering-tolerant construction of a Scene. Used by tests and by the eventual DSL
    // loader to assemble a timeline; Build() returns a Scene with commands sorted by timestamp
    // (stable, so ties keep insertion order) and durationMs defaulted to the last command's time.
    class SceneBuilder
    {
    public:
        explicit SceneBuilder(std::string name = {});

        SceneBuilder& At(uint64_t atMs, Command command);

        // Convenience for "right now" when recording live; equivalent to At(0, ...).
        SceneBuilder& Then(Command command);

        SceneBuilder& WithDuration(uint64_t durationMs);

        Scene Build() const;

    private:
        std::string _name;
        uint64_t _duration = 0;
        bool _durationExplicit = false;
        std::vector<TimedCommand> _commands;
    };
}

#endif // MOD_CINEMATICS_CORE_SCENE_SCENEBUILDER_H
