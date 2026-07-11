#ifndef MOD_CINEMATICS_CORE_MATH_EASING_H
#define MOD_CINEMATICS_CORE_MATH_EASING_H

namespace Cinematics
{
    // Easing curves for camera moves and dialogue timing. "Filmic" motion comes from ease-in-out,
    // not linear interpolation, so this is a first-class core concept rather than an adapter detail.
    enum class EaseKind
    {
        Linear,
        EaseIn,     // slow start, quadratic
        EaseOut,    // slow stop, quadratic
        EaseInOut,  // slow start and stop, cubic smoothstep
        SmoothStep  // Hermite smoothstep (alias kept explicit for DSL readability)
    };

    // Map normalised progress t in [0, 1] through the chosen curve. Input is clamped to [0, 1];
    // output is likewise in [0, 1] with f(0) == 0 and f(1) == 1 for every curve.
    float ApplyEase(EaseKind kind, float t);
}

#endif // MOD_CINEMATICS_CORE_MATH_EASING_H
