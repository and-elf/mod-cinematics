#ifndef MOD_CINEMATICS_CORE_TIMELINE_SCHEDULER_H
#define MOD_CINEMATICS_CORE_TIMELINE_SCHEDULER_H

#include "scene/Scene.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace Cinematics
{
    // Deterministic timeline cursor. Given a scene's timed commands, Advance(elapsedMs) returns
    // every command whose timestamp is at or before elapsedMs and has not yet been emitted, in
    // timeline order. Elapsed time is scene-relative and expected to be monotonically increasing
    // (the runtime feeds it now - startTime). No wall-clock, no side effects: this is the heart of
    // the engine and is exhaustively unit-tested.
    class Scheduler
    {
    public:
        void Load(std::vector<TimedCommand> timeline);

        // Emit commands due by elapsedMs (inclusive) that have not fired yet. If elapsedMs jumps
        // past several commands in one call (a laggy tick), all of them are returned in order —
        // the timeline never silently drops a beat.
        std::vector<Command> Advance(uint64_t elapsedMs);

        // Rewind the cursor to the start without discarding the loaded timeline (for replays).
        void Rewind();

        bool Finished() const { return _cursor >= _timeline.size(); }
        std::size_t Pending() const { return _timeline.size() - _cursor; }

    private:
        std::vector<TimedCommand> _timeline; // sorted ascending by atMs
        std::size_t _cursor = 0;
    };
}

#endif // MOD_CINEMATICS_CORE_TIMELINE_SCHEDULER_H
