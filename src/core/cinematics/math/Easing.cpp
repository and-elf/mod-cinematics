#include "Easing.h"

namespace Cinematics
{
    namespace
    {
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
    }

    float ApplyEase(EaseKind kind, float t)
    {
        t = Clamp01(t);
        switch (kind)
        {
            case EaseKind::Linear:
                return t;
            case EaseKind::EaseIn:
                return t * t;
            case EaseKind::EaseOut:
                return t * (2.0f - t);
            case EaseKind::EaseInOut:
            case EaseKind::SmoothStep:
                // Classic Hermite smoothstep: 3t^2 - 2t^3.
                return t * t * (3.0f - 2.0f * t);
        }
        return t;
    }
}
