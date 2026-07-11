#include "scene/SceneRecorder.h"
#include <utility>

namespace Cinematics
{
    void SceneRecorder::Start(uint64_t nowMs)
    {
        _recording = true;
        _startMs = nowMs;
        _commands.clear();
    }

    void SceneRecorder::Capture(uint64_t nowMs, Command command)
    {
        if (!_recording)
        {
            return;
        }

        // Guard against a clock that appears to go backwards (should not happen with a monotonic
        // source, but keeps timestamps non-negative regardless).
        uint64_t const at = nowMs > _startMs ? nowMs - _startMs : 0;
        _commands.push_back(TimedCommand{at, std::move(command)});
    }

    Scene SceneRecorder::Snapshot(std::string name) const
    {
        Scene scene;
        scene.name = std::move(name);
        scene.timeline = _commands;
        scene.durationMs = _commands.empty() ? 0 : _commands.back().atMs;
        return scene;
    }

    void SceneRecorder::Clear()
    {
        _recording = false;
        _startMs = 0;
        _commands.clear();
    }
}
