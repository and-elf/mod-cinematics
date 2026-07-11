#include "Spline.h"
#include <cstddef>

namespace Cinematics
{
    namespace
    {
        // Catmull-Rom basis for the segment between p1 and p2, with neighbours p0 and p3.
        // Local parameter u in [0, 1]. Tension is the standard 0.5 (centripetal-ish uniform form).
        float CatmullRom1D(float p0, float p1, float p2, float p3, float u)
        {
            float const u2 = u * u;
            float const u3 = u2 * u;
            return 0.5f * ((2.0f * p1)
                + (-p0 + p2) * u
                + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * u2
                + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * u3);
        }

        float Clamp01(float t)
        {
            if (t < 0.0f)
            {
                return 0.0f;
            }
            if (t > 1.0f)
            {
                return 1.0f;
            }
            return t;
        }

        // Resolve global t into (segment index, local u) and the four control points of that
        // segment with endpoint duplication. Returns false only for the empty-input case.
        bool Locate(std::vector<Position> const& pts, float t, Position& p0, Position& p1, Position& p2, Position& p3, float& u)
        {
            if (pts.empty())
            {
                return false;
            }

            std::size_t const segments = pts.size() - 1;
            if (segments == 0)
            {
                // Single point: everything maps to it.
                p0 = p1 = p2 = p3 = pts[0];
                u = 0.0f;
                return true;
            }

            float const scaled = Clamp01(t) * static_cast<float>(segments);
            std::size_t seg = static_cast<std::size_t>(scaled);
            if (seg >= segments)
            {
                seg = segments - 1; // t == 1.0 lands exactly on the last segment's end
            }
            u = scaled - static_cast<float>(seg);

            auto at = [&](std::size_t i) -> Position const&
            {
                return pts[i];
            };

            p1 = at(seg);
            p2 = at(seg + 1);
            p0 = seg == 0 ? at(seg) : at(seg - 1);
            p3 = (seg + 2) < pts.size() ? at(seg + 2) : at(seg + 1);
            return true;
        }
    }

    Position SampleCatmullRom(std::vector<Position> const& points, float t)
    {
        Position p0, p1, p2, p3;
        float u = 0.0f;
        if (!Locate(points, t, p0, p1, p2, p3, u))
        {
            return Position{};
        }

        return Position{
            CatmullRom1D(p0.x, p1.x, p2.x, p3.x, u),
            CatmullRom1D(p0.y, p1.y, p2.y, p3.y, u),
            CatmullRom1D(p0.z, p1.z, p2.z, p3.z, u),
            CatmullRom1D(p0.o, p1.o, p2.o, p3.o, u)
        };
    }

    Position SampleCatmullRomLookingAt(std::vector<Position> const& points, float t, Position const& focus)
    {
        Position pos = SampleCatmullRom(points, t);
        pos.o = OrientationTo(pos, focus);
        return pos;
    }
}
