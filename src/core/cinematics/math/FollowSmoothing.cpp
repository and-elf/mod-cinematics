#include "FollowSmoothing.h"
#include <cmath>

namespace Cinematics
{
    FollowSmoother::FollowSmoother(float smoothing)
        : _smoothing(smoothing < 0.0f ? 0.0f : (smoothing >= 1.0f ? 0.999f : smoothing))
    {
    }

    void FollowSmoother::Snap(Position const& to)
    {
        _current = to;
        _initialised = true;
    }

    Position FollowSmoother::Step(Position const& target, float dtMs)
    {
        if (!_initialised)
        {
            Snap(target);
            return _current;
        }

        if (_smoothing <= 0.0f || dtMs <= 0.0f)
        {
            _current = target;
            return _current;
        }

        // Frame-rate independence: fraction retained per 1000 ms is `_smoothing`, so over dtMs the
        // retained fraction is smoothing^(dtMs/1000). alpha is how far we move toward the target.
        float const retained = std::pow(_smoothing, dtMs / 1000.0f);
        float const alpha = 1.0f - retained;
        _current = Lerp(_current, target, alpha);
        return _current;
    }
}
