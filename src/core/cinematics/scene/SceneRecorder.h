#ifndef MOD_CINEMATICS_CORE_SCENE_SCENERECORDER_H
#define MOD_CINEMATICS_CORE_SCENE_SCENERECORDER_H

#include "scene/Scene.h"

namespace Cinematics
{
    // The bridge from "live GM authoring" to "replayable take". As the director issues live
    // commands the adapter feeds each one here with the current clock; the recorder stamps them
    // relative to the first command so the captured Scene starts at t=0. Snapshot() then yields a
    // Scene that `.cinema take` can replay deterministically — the same mechanism the DSL will feed.
    class SceneRecorder
    {
    public:
        void Start(uint64_t nowMs);
        bool IsRecording() const { return _recording; }

        // Record a command observed at absolute clock time nowMs.
        void Capture(uint64_t nowMs, Command command);

        // Finish recording and return the captured scene (commands relative to Start()).
        Scene Snapshot(std::string name = {}) const;

        void Clear();

    private:
        bool _recording = false;
        uint64_t _startMs = 0;
        std::vector<TimedCommand> _commands;
    };
}

#endif // MOD_CINEMATICS_CORE_SCENE_SCENERECORDER_H
