#ifndef MOD_CINEMATICS_SRC_CINEMATICACTORCONTROLLER_H
#define MOD_CINEMATICS_SRC_CINEMATICACTORCONTROLLER_H

#include "ports/IActorController.h"
#include "ObjectGuid.h"
#include <unordered_map>

class Player;
class Creature;

namespace Cinematics
{
    // Production IActorController. Actors are TempSummon creatures owned by the operator's scene,
    // set to REACT_PASSIVE and immune so combat AI never fights the timeline. The logical ActorId
    // (a string) is mapped to the spawned creature's ObjectGuid; per project rules we store GUIDs,
    // never raw Creature*, and resolve at use time.
    class CinematicActorController : public IActorController
    {
    public:
        explicit CinematicActorController(ObjectGuid operatorGuid);

        void Spawn(ActorId const& id, uint32_t creatureEntry, Position const& at) override;
        void Despawn(ActorId const& id) override;
        void Move(ActorId const& id, std::vector<Position> const& path, float speedRate, bool run) override;
        void FacePosition(ActorId const& id, Position const& point) override;
        void FaceTarget(ActorId const& id, ActorId const& target) override;
        void Emote(ActorId const& id, uint32_t emoteId, bool loop) override;
        void SetSpeed(ActorId const& id, float speedRate) override;

        // Tear down every actor this controller spawned (end of scene / session).
        void DespawnAll();

        // Exposed so the camera/presenter can resolve an actor the director referenced.
        ObjectGuid GuidOf(ActorId const& id) const;

    private:
        Player* Operator() const;
        Creature* Resolve(ActorId const& id) const;

        ObjectGuid _operatorGuid;
        std::unordered_map<ActorId, ObjectGuid> _actors;
    };
}

#endif // MOD_CINEMATICS_SRC_CINEMATICACTORCONTROLLER_H
