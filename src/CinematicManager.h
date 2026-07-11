#ifndef MOD_CINEMATICS_SRC_CINEMATICMANAGER_H
#define MOD_CINEMATICS_SRC_CINEMATICMANAGER_H

#include "CinematicActorController.h"
#include "CinematicCameraController.h"
#include "CinematicPresenter.h"
#include "ServerClock.h"
#include "commands/Commands.h"
#include "commands/Dispatcher.h"
#include "runtime/CinematicRuntime.h"
#include "scene/Scene.h"
#include "scene/SceneRecorder.h"
#include "ObjectGuid.h"
#include <memory>
#include <string>
#include <unordered_map>

class Player;

namespace Cinematics
{
    // One director's live workspace: the wired-up controllers + dispatcher + runtime + recorder for
    // a single operator. The controllers hold only the operator's GUID, so a session survives the
    // operator moving around; it is torn down on logout or `.cinema end`.
    struct CinematicSession
    {
        explicit CinematicSession(ObjectGuid operatorGuid, uint32_t dollyEntry, IClock& clock);

        ObjectGuid operatorGuid;
        std::unique_ptr<CinematicActorController> actors;
        std::unique_ptr<CinematicCameraController> camera;
        std::unique_ptr<CinematicPresenter> presenter;
        std::unique_ptr<CommandDispatcher> dispatcher;
        std::unique_ptr<CinematicRuntime> runtime;
        SceneRecorder recorder;
    };

    // Module singleton (sCinematicMgr). Owns every active session, drives their runtimes off the
    // world tick, routes live GM commands, and keeps a small in-memory library of recorded takes.
    class CinematicManager
    {
    public:
        static CinematicManager* instance();

        // Called from the WorldScript tick: advance every playing runtime.
        void Update();

        CinematicSession& GetOrCreateSession(Player* op);
        bool HasSession(ObjectGuid guid) const;
        void EndSession(ObjectGuid guid);

        // Live authoring: apply a command immediately, and record it if a take is being captured.
        void Emit(Player* op, Command command);

        // Take capture + replay.
        void RecordStart(Player* op);
        void RecordStop(Player* op, std::string const& name);
        bool PlayTake(Player* op, std::string const& name);
        void Stop(Player* op);

    private:
        CinematicManager() = default;

        ServerClock _clock;
        uint32_t _dollyEntry = 990200; // overridden from config at load
        std::unordered_map<ObjectGuid, std::unique_ptr<CinematicSession>> _sessions;
        std::unordered_map<std::string, Scene> _takes;

    public:
        void SetDollyEntry(uint32_t entry) { _dollyEntry = entry; }
    };
}

#define sCinematicMgr Cinematics::CinematicManager::instance()

#endif // MOD_CINEMATICS_SRC_CINEMATICMANAGER_H
