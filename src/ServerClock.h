#ifndef MOD_CINEMATICS_SRC_SERVERCLOCK_H
#define MOD_CINEMATICS_SRC_SERVERCLOCK_H

#include "common/Clock.h"
#include "Timer.h"

namespace Cinematics
{
    // Production IClock: the server's monotonic millisecond tick. The pure core never reads time
    // directly (determinism) — it is handed this. getMSTime() is the same source the core's
    // EventMap/TaskScheduler use, so the cinematic timeline stays in lockstep with the world tick.
    class ServerClock : public IClock
    {
    public:
        uint64_t NowMs() const override
        {
            return static_cast<uint64_t>(getMSTime());
        }
    };
}

#endif // MOD_CINEMATICS_SRC_SERVERCLOCK_H
