#ifndef MOD_CINEMATICS_CORE_COMMON_CLOCK_H
#define MOD_CINEMATICS_CORE_COMMON_CLOCK_H

#include <cstdint>

namespace Cinematics
{
    // Injected monotonic millisecond clock. The core never reads the wall clock directly — the
    // whole timeline engine is deterministic and driven off this. Production wraps the server's
    // millisecond tick source; tests inject a FakeClock they advance by hand.
    class IClock
    {
    public:
        virtual ~IClock() = default;

        // Monotonic milliseconds since an arbitrary but fixed epoch. Only differences are meaningful.
        virtual uint64_t NowMs() const = 0;
    };
}

#endif // MOD_CINEMATICS_CORE_COMMON_CLOCK_H
