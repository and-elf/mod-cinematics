#include "CinematicManager.h"
#include "Player.h"
#include <utility>

namespace Cinematics
{
    CinematicSession::CinematicSession(ObjectGuid guid, uint32_t dollyEntry, IClock& clock)
        : operatorGuid(guid)
    {
        actors = std::make_unique<CinematicActorController>(guid);
        camera = std::make_unique<CinematicCameraController>(guid, dollyEntry, *actors);
        presenter = std::make_unique<CinematicPresenter>(guid, *actors);
        dispatcher = std::make_unique<CommandDispatcher>(*actors, *camera, *presenter);
        runtime = std::make_unique<CinematicRuntime>(clock, *dispatcher);
    }

    CinematicManager* CinematicManager::instance()
    {
        static CinematicManager mgr;
        return &mgr;
    }

    void CinematicManager::Update()
    {
        for (auto const& [guid, session] : _sessions)
        {
            session->runtime->Update();
        }
    }

    bool CinematicManager::HasSession(ObjectGuid guid) const
    {
        return _sessions.find(guid) != _sessions.end();
    }

    CinematicSession& CinematicManager::GetOrCreateSession(Player* op)
    {
        ObjectGuid const guid = op->GetGUID();
        auto it = _sessions.find(guid);
        if (it == _sessions.end())
        {
            it = _sessions.emplace(guid, std::make_unique<CinematicSession>(guid, _dollyEntry, _clock)).first;
        }
        return *it->second;
    }

    void CinematicManager::EndSession(ObjectGuid guid)
    {
        auto it = _sessions.find(guid);
        if (it == _sessions.end())
        {
            return;
        }

        it->second->runtime->Stop();
        it->second->camera->Teardown();
        it->second->actors->DespawnAll();
        _sessions.erase(it);
    }

    void CinematicManager::Emit(Player* op, Command command)
    {
        CinematicSession& session = GetOrCreateSession(op);
        if (session.recorder.IsRecording())
        {
            session.recorder.Capture(_clock.NowMs(), command);
        }
        session.dispatcher->Dispatch(command);
    }

    void CinematicManager::RecordStart(Player* op)
    {
        GetOrCreateSession(op).recorder.Start(_clock.NowMs());
    }

    void CinematicManager::RecordStop(Player* op, std::string const& name)
    {
        CinematicSession& session = GetOrCreateSession(op);
        _takes[name] = session.recorder.Snapshot(name);
        session.recorder.Clear();
    }

    bool CinematicManager::PlayTake(Player* op, std::string const& name)
    {
        auto it = _takes.find(name);
        if (it == _takes.end())
        {
            return false;
        }
        GetOrCreateSession(op).runtime->Play(it->second);
        return true;
    }

    void CinematicManager::Stop(Player* op)
    {
        if (HasSession(op->GetGUID()))
        {
            GetOrCreateSession(op).runtime->Stop();
        }
    }
}
