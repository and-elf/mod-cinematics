#ifndef MOD_CINEMATICS_CORE_MATH_SPLINE_H
#define MOD_CINEMATICS_CORE_MATH_SPLINE_H

#include "common/Vec3.h"
#include <vector>

namespace Cinematics
{
    // Camera dolly paths are sampled as Catmull-Rom splines: the curve passes through every control
    // point (unlike a raw Bezier) so an author placing waypoints gets exactly those positions, with
    // smooth C1-continuous motion between them. This is the geometry behind "camera: mode: spline".
    //
    // t is global progress in [0, 1] across the whole path. Endpoints are duplicated so the first
    // and last segments behave (no phantom control point needed from the caller).
    //
    // Degenerate inputs: 0 points -> origin; 1 point -> that point; 2 points -> straight lerp.
    // Orientation (Position::o) is linearly interpolated across the active segment; use
    // SampleCatmullRomLookingAt when the camera should instead face a focus target.
    Position SampleCatmullRom(std::vector<Position> const& points, float t);

    // As above, but the returned orientation faces `focus` from the sampled position (framing a
    // subject while the dolly tracks its own path — a "spline + focus" shot).
    Position SampleCatmullRomLookingAt(std::vector<Position> const& points, float t, Position const& focus);
}

#endif // MOD_CINEMATICS_CORE_MATH_SPLINE_H
