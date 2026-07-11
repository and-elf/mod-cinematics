#ifndef MOD_CINEMATICS_CORE_PORTS_ICAMERACONTROLLER_H
#define MOD_CINEMATICS_CORE_PORTS_ICAMERACONTROLLER_H

#include "common/Ids.h"
#include "common/Vec3.h"
#include "math/Easing.h"
#include <cstdint>
#include <optional>
#include <vector>

namespace Cinematics
{
    // Port: drive the "camera". The production adapter (AcoreCameraController) implements this with
    // an invisible flying dolly creature the operator's client viewpoint is bound to (far-sight).
    // Note on constraints: FOV / true slow-motion are NOT server-controllable on 3.3.5a and are
    // deliberately absent from this port — they belong to the operator's client or post-production.
    class ICameraController
    {
    public:
        virtual ~ICameraController() = default;

        // Bind / release the operator's client viewpoint to the dolly.
        virtual void Bind() = 0;
        virtual void Release() = 0;

        // Move the dolly to a fixed position over durationMs (0 == snap), eased.
        virtual void DollyTo(Position const& to, uint32_t durationMs, EaseKind ease) = 0;

        // Travel a Catmull-Rom spline over durationMs; if focus is set, face that actor while moving.
        virtual void Spline(std::vector<Position> const& points, uint32_t durationMs, EaseKind ease,
            std::optional<ActorId> const& focus) = 0;

        // Trail an actor at an offset with filmic lag (smoothing in [0, 1)).
        virtual void Follow(ActorId const& target, float distance, float angle, float height, float smoothing) = 0;
    };
}

#endif // MOD_CINEMATICS_CORE_PORTS_ICAMERACONTROLLER_H
