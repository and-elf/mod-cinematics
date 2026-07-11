#ifndef MOD_CINEMATICS_TESTS_FAKES_FAKECONTROLLERS_H
#define MOD_CINEMATICS_TESTS_FAKES_FAKECONTROLLERS_H

#include "ports/IActorController.h"
#include "ports/ICameraController.h"
#include "ports/IStagePresenter.h"
#include <string>
#include <vector>

namespace Cinematics::Test
{
    // Recording fakes: every port call is appended to a human-readable log line plus a typed record.
    // Tests assert against these instead of a running server, which is the entire point of the
    // pure-core / adapter split.

    class FakeActorController : public IActorController
    {
    public:
        struct SpawnRec { ActorId id; uint32_t entry; Position at; };
        struct MoveRec { ActorId id; std::vector<Position> path; float speed; bool run; };
        struct EmoteRec { ActorId id; uint32_t emoteId; bool loop; };

        std::vector<SpawnRec> spawns;
        std::vector<ActorId> despawns;
        std::vector<MoveRec> moves;
        std::vector<EmoteRec> emotes;
        std::vector<std::string> log;

        void Spawn(ActorId const& id, uint32_t entry, Position const& at) override
        {
            spawns.push_back({id, entry, at});
            log.push_back("spawn:" + id);
        }
        void Despawn(ActorId const& id) override
        {
            despawns.push_back(id);
            log.push_back("despawn:" + id);
        }
        void Move(ActorId const& id, std::vector<Position> const& path, float speed, bool run) override
        {
            moves.push_back({id, path, speed, run});
            log.push_back("move:" + id);
        }
        void FacePosition(ActorId const& id, Position const&) override { log.push_back("facepos:" + id); }
        void FaceTarget(ActorId const& id, ActorId const& target) override { log.push_back("facetgt:" + id + ">" + target); }
        void Emote(ActorId const& id, uint32_t emoteId, bool loop) override
        {
            emotes.push_back({id, emoteId, loop});
            log.push_back("emote:" + id);
        }
        void SetSpeed(ActorId const& id, float) override { log.push_back("speed:" + id); }
    };

    class FakeCameraController : public ICameraController
    {
    public:
        struct FollowRec { ActorId target; float distance; float angle; float height; float smoothing; };

        int binds = 0;
        int releases = 0;
        std::vector<Position> dollyTargets;
        std::vector<FollowRec> follows;
        std::vector<std::string> log;

        void Bind() override { ++binds; log.push_back("bind"); }
        void Release() override { ++releases; log.push_back("release"); }
        void DollyTo(Position const& to, uint32_t, EaseKind) override { dollyTargets.push_back(to); log.push_back("dolly"); }
        void Spline(std::vector<Position> const&, uint32_t, EaseKind, std::optional<ActorId> const&) override { log.push_back("spline"); }
        void Follow(ActorId const& target, float distance, float angle, float height, float smoothing) override
        {
            follows.push_back({target, distance, angle, height, smoothing});
            log.push_back("follow:" + target);
        }
    };

    class FakeStagePresenter : public IStagePresenter
    {
    public:
        std::vector<std::string> lines;
        void Say(std::optional<ActorId> const& speaker, std::string const& text, uint32_t) override
        {
            lines.push_back((speaker ? *speaker : std::string("narrator")) + ": " + text);
        }
    };
}

#endif // MOD_CINEMATICS_TESTS_FAKES_FAKECONTROLLERS_H
