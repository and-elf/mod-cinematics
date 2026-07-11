#ifndef MOD_CINEMATICS_CORE_SCENE_SCENE_H
#define MOD_CINEMATICS_CORE_SCENE_SCENE_H

#include "commands/Commands.h"
#include <cstdint>
#include <string>
#include <vector>

namespace Cinematics
{
    // A command stamped with the scene-relative millisecond at which it fires.
    struct TimedCommand
    {
        uint64_t atMs = 0;
        Command command;
    };

    // A fully-resolved cinematic: an ordered set of timed commands plus metadata. This is the
    // compilation target of both the (future) JSON DSL and the live command recorder — the runtime
    // only ever executes a Scene, so everything downstream is format-agnostic.
    struct Scene
    {
        std::string name;
        uint64_t durationMs = 0; // for progress/UI; playback ends when the last command has fired
        std::vector<TimedCommand> timeline;
    };
}

#endif // MOD_CINEMATICS_CORE_SCENE_SCENE_H
