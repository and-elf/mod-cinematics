#ifndef MOD_CINEMATICS_CORE_RUNTIME_CINEMATICRUNTIME_H
#define MOD_CINEMATICS_CORE_RUNTIME_CINEMATICRUNTIME_H

#include "commands/Dispatcher.h"
#include "scene/Scene.h"
#include "timeline/Scheduler.h"
#include <cstdint>

namespace Cinematics
{
    class IClock;

    // Plays a Scene. Owns the timeline cursor and, on each Update(), reads the injected clock,
    // computes scene-relative elapsed time, and dispatches every newly-due command. Entirely pure
    // (clock + ports are injected), so a whole cinematic can be played forward in a unit test by
    // advancing a FakeClock and asserting the fake controllers received the right calls at the
    // right times.
    class CinematicRuntime
    {
    public:
        CinematicRuntime(IClock& clock, CommandDispatcher& dispatcher);

        // Begin playback of `scene`; the current clock reading becomes t=0.
        void Play(Scene scene);

        // Dispatch any commands now due. Call once per server tick (or per test step). Returns the
        // number of commands dispatched this call. When the timeline is exhausted, playback ends.
        std::size_t Update();

        // Stop immediately; no further commands fire. (Does not itself tear down actors — the
        // adapter decides teardown policy.)
        void Stop();

        bool IsPlaying() const { return _playing; }
        Scene const& Current() const { return _scene; }

    private:
        IClock& _clock;
        CommandDispatcher& _dispatcher;
        Scheduler _scheduler;
        Scene _scene;
        uint64_t _startMs = 0;
        bool _playing = false;
    };
}

#endif // MOD_CINEMATICS_CORE_RUNTIME_CINEMATICRUNTIME_H
