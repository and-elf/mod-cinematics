#ifndef MOD_CINEMATICS_CORE_COMMON_VEC3_H
#define MOD_CINEMATICS_CORE_COMMON_VEC3_H

#include <cmath>

namespace Cinematics
{
    // Plain world position (WoW axes: x/y ground plane, z up) plus a facing orientation in radians.
    // Pure POD — the core reasons about geometry without any AzerothCore type.
    struct Position
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float o = 0.0f; // orientation (radians), only meaningful for actors/cameras that face

        friend bool operator==(Position const& a, Position const& b) = default;
    };

    inline Position Lerp(Position const& a, Position const& b, float t)
    {
        return Position{
            a.x + (b.x - a.x) * t,
            a.y + (b.y - a.y) * t,
            a.z + (b.z - a.z) * t,
            a.o + (b.o - a.o) * t
        };
    }

    inline float Distance3D(Position const& a, Position const& b)
    {
        float const dx = a.x - b.x;
        float const dy = a.y - b.y;
        float const dz = a.z - b.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

    // Orientation that makes `from` face `to` on the ground plane (radians in [0, 2pi)).
    inline float OrientationTo(Position const& from, Position const& to)
    {
        float angle = std::atan2(to.y - from.y, to.x - from.x);
        if (angle < 0.0f)
        {
            angle += 2.0f * static_cast<float>(M_PI);
        }
        return angle;
    }
}

#endif // MOD_CINEMATICS_CORE_COMMON_VEC3_H
