#include "timeline/Scheduler.h"
#include <algorithm>
#include <utility>

namespace Cinematics
{
    void Scheduler::Load(std::vector<TimedCommand> timeline)
    {
        _timeline = std::move(timeline);
        std::stable_sort(_timeline.begin(), _timeline.end(),
            [](TimedCommand const& a, TimedCommand const& b)
            {
                return a.atMs < b.atMs;
            });
        _cursor = 0;
    }

    std::vector<Command> Scheduler::Advance(uint64_t elapsedMs)
    {
        std::vector<Command> due;
        while (_cursor < _timeline.size() && _timeline[_cursor].atMs <= elapsedMs)
        {
            due.push_back(_timeline[_cursor].command);
            ++_cursor;
        }
        return due;
    }

    void Scheduler::Rewind()
    {
        _cursor = 0;
    }
}
