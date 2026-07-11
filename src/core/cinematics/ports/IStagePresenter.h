#ifndef MOD_CINEMATICS_CORE_PORTS_ISTAGEPRESENTER_H
#define MOD_CINEMATICS_CORE_PORTS_ISTAGEPRESENTER_H

#include "common/Ids.h"
#include <cstdint>
#include <optional>
#include <string>

namespace Cinematics
{
    // Port: non-actor, non-camera presentation — dialogue lines (and later ambient FX / audio
    // cues). Kept separate from the actor port so a headless test rig can capture the "script" of
    // spoken lines independently of staging.
    class IStagePresenter
    {
    public:
        virtual ~IStagePresenter() = default;

        // Emit a dialogue line. speaker == nullopt is a narrator/system line.
        virtual void Say(std::optional<ActorId> const& speaker, std::string const& text, uint32_t durationMs) = 0;
    };
}

#endif // MOD_CINEMATICS_CORE_PORTS_ISTAGEPRESENTER_H
