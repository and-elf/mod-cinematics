#ifndef MOD_CINEMATICS_CORE_MATH_FOLLOWSMOOTHING_H
#define MOD_CINEMATICS_CORE_MATH_FOLLOWSMOOTHING_H

#include "common/Vec3.h"

namespace Cinematics
{
    // What separates a "gameplay /follow" from a "filmic tracking shot" is lag: the camera trails
    // its ideal position and eases in, rather than snapping. This is frame-rate-independent
    // exponential smoothing (a.k.a. a critically-damped-ish lag): the camera covers a fixed
    // fraction of the remaining distance per unit time, regardless of tick length.
    //
    // `smoothing` in [0, 1): 0 = rigid (snaps to target), higher = laggier/heavier. dtMs is the
    // elapsed milliseconds since the previous update. Orientation is smoothed alongside position.
    class FollowSmoother
    {
    public:
        explicit FollowSmoother(float smoothing = 0.15f);

        // Reset the tracked position (e.g. when a shot begins) so there is no initial swoop-in.
        void Snap(Position const& to);

        // Advance one step toward `target` and return the new smoothed camera position.
        Position Step(Position const& target, float dtMs);

        Position Current() const { return _current; }

    private:
        Position _current{};
        float _smoothing;
        bool _initialised = false;
    };
}

#endif // MOD_CINEMATICS_CORE_MATH_FOLLOWSMOOTHING_H
