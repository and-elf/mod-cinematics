#ifndef MOD_CINEMATICS_TESTS_FAKES_FAKECLOCK_H
#define MOD_CINEMATICS_TESTS_FAKES_FAKECLOCK_H

#include "common/Clock.h"

namespace Cinematics::Test
{
    // Hand-advanced clock: tests set the "current" millisecond directly, so the timeline engine is
    // driven deterministically with no real time involved.
    class FakeClock : public IClock
    {
    public:
        uint64_t NowMs() const override { return _now; }

        void Set(uint64_t ms) { _now = ms; }
        void Advance(uint64_t deltaMs) { _now += deltaMs; }

    private:
        uint64_t _now = 0;
    };
}

#endif // MOD_CINEMATICS_TESTS_FAKES_FAKECLOCK_H
