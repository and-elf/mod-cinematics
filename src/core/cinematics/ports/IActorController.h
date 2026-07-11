#ifndef MOD_CINEMATICS_CORE_PORTS_IACTORCONTROLLER_H
#define MOD_CINEMATICS_CORE_PORTS_IACTORCONTROLLER_H

#include "common/Ids.h"
#include "common/Vec3.h"
#include <cstdint>
#include <vector>

namespace Cinematics
{
    // Port: drive on-stage actor puppets. The production adapter (AcoreActorController) implements
    // this over TempSummon creatures set to REACT_PASSIVE with MotionMaster + emote control; tests
    // implement it as a FakeActorController that just records the calls. The core only ever talks
    // to this interface, never to a Creature*.
    class IActorController
    {
    public:
        virtual ~IActorController() = default;

        // Summon (or re-address) the puppet named `id` from a world creature_template entry.
        virtual void Spawn(ActorId const& id, uint32_t creatureEntry, Position const& at) = 0;
        virtual void Despawn(ActorId const& id) = 0;

        // Walk/run the puppet along a waypoint path at a speed multiplier.
        virtual void Move(ActorId const& id, std::vector<Position> const& path, float speedRate, bool run) = 0;

        virtual void FacePosition(ActorId const& id, Position const& point) = 0;
        virtual void FaceTarget(ActorId const& id, ActorId const& target) = 0;

        // emoteId is a raw client emote id; loop selects one-shot vs. persistent emote state.
        virtual void Emote(ActorId const& id, uint32_t emoteId, bool loop) = 0;

        virtual void SetSpeed(ActorId const& id, float speedRate) = 0;
    };
}

#endif // MOD_CINEMATICS_CORE_PORTS_IACTORCONTROLLER_H
