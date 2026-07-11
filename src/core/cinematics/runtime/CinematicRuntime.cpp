#include "runtime/CinematicRuntime.h"
#include "common/Clock.h"
#include <utility>

namespace Cinematics
{
    CinematicRuntime::CinematicRuntime(IClock& clock, CommandDispatcher& dispatcher)
        : _clock(clock), _dispatcher(dispatcher)
    {
    }

    void CinematicRuntime::Play(Scene scene)
    {
        _scene = std::move(scene);
        _scheduler.Load(_scene.timeline);
        _startMs = _clock.NowMs();
        _playing = true;
    }

    std::size_t CinematicRuntime::Update()
    {
        if (!_playing)
        {
            return 0;
        }

        uint64_t const now = _clock.NowMs();
        uint64_t const elapsed = now > _startMs ? now - _startMs : 0;

        std::vector<Command> const due = _scheduler.Advance(elapsed);
        for (Command const& command : due)
        {
            _dispatcher.Dispatch(command);
        }

        if (_scheduler.Finished())
        {
            _playing = false;
        }

        return due.size();
    }

    void CinematicRuntime::Stop()
    {
        _playing = false;
    }
}
