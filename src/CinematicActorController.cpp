#include "CinematicActorController.h"
#include "Creature.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SharedDefines.h"
#include "TemporarySummon.h"
#include "Log.h"

namespace Cinematics
{
    namespace
    {
        // Convert our engine-agnostic waypoints into the movement system's point array.
        Movement::PointsArray ToPointsArray(std::vector<Position> const& path)
        {
            Movement::PointsArray points;
            points.reserve(path.size());
            for (Position const& p : path)
            {
                points.emplace_back(p.x, p.y, p.z);
            }
            return points;
        }
    }

    CinematicActorController::CinematicActorController(ObjectGuid operatorGuid)
        : _operatorGuid(operatorGuid)
    {
    }

    Player* CinematicActorController::Operator() const
    {
        return ObjectAccessor::FindPlayer(_operatorGuid);
    }

    Creature* CinematicActorController::Resolve(ActorId const& id) const
    {
        auto const it = _actors.find(id);
        if (it == _actors.end())
        {
            return nullptr;
        }
        Player* op = Operator();
        return op ? ObjectAccessor::GetCreature(*op, it->second) : nullptr;
    }

    ObjectGuid CinematicActorController::GuidOf(ActorId const& id) const
    {
        auto const it = _actors.find(id);
        return it == _actors.end() ? ObjectGuid::Empty : it->second;
    }

    void CinematicActorController::Spawn(ActorId const& id, uint32_t creatureEntry, Position const& at)
    {
        Player* op = Operator();
        if (!op)
        {
            return;
        }

        // Re-spawning an existing actor id: despawn the old puppet first.
        Despawn(id);

        Position pos(at.x, at.y, at.z, at.o);
        TempSummon* summon = op->SummonCreature(creatureEntry, pos, TEMPSUMMON_MANUAL_DESPAWN);
        if (!summon)
        {
            LOG_WARN("module.cinematics", "actor '{}' failed to summon creature entry {}", id, creatureEntry);
            return;
        }

        // Take the puppet fully off the combat grid: no AI target selection, no aggro, no damage.
        summon->SetReactState(REACT_PASSIVE);
        summon->SetImmuneToAll(true);
        summon->SetFaction(35); // FACTION_FRIENDLY: never hostile to anyone on stage

        _actors[id] = summon->GetGUID();
    }

    void CinematicActorController::Despawn(ActorId const& id)
    {
        if (Creature* c = Resolve(id))
        {
            c->DespawnOrUnsummon();
        }
        _actors.erase(id);
    }

    void CinematicActorController::DespawnAll()
    {
        for (auto const& [id, guid] : _actors)
        {
            if (Player* op = Operator())
            {
                if (Creature* c = ObjectAccessor::GetCreature(*op, guid))
                {
                    c->DespawnOrUnsummon();
                }
            }
        }
        _actors.clear();
    }

    void CinematicActorController::Move(ActorId const& id, std::vector<Position> const& path, float speedRate, bool run)
    {
        Creature* c = Resolve(id);
        if (!c || path.empty())
        {
            return;
        }

        c->SetWalk(!run);
        c->SetSpeedRate(run ? MOVE_RUN : MOVE_WALK, speedRate);

        if (path.size() == 1)
        {
            c->GetMotionMaster()->MovePoint(0, path[0].x, path[0].y, path[0].z);
            return;
        }

        Movement::PointsArray points = ToPointsArray(path);
        c->GetMotionMaster()->MoveSplinePath(&points);
    }

    void CinematicActorController::FacePosition(ActorId const& id, Position const& point)
    {
        if (Creature* c = Resolve(id))
        {
            c->SetFacingTo(OrientationTo(Position{c->GetPositionX(), c->GetPositionY(), c->GetPositionZ(), 0.0f}, point));
        }
    }

    void CinematicActorController::FaceTarget(ActorId const& id, ActorId const& target)
    {
        Creature* c = Resolve(id);
        Creature* t = Resolve(target);
        if (c && t)
        {
            c->SetFacingToObject(t);
        }
    }

    void CinematicActorController::Emote(ActorId const& id, uint32_t emoteId, bool loop)
    {
        Creature* c = Resolve(id);
        if (!c)
        {
            return;
        }

        if (loop)
        {
            c->SetEmoteState(static_cast<Emote>(emoteId)); // persistent (UNIT_NPC_EMOTESTATE)
        }
        else
        {
            c->HandleEmoteCommand(emoteId); // one-shot
        }
    }

    void CinematicActorController::SetSpeed(ActorId const& id, float speedRate)
    {
        if (Creature* c = Resolve(id))
        {
            c->SetSpeedRate(MOVE_WALK, speedRate);
            c->SetSpeedRate(MOVE_RUN, speedRate);
        }
    }
}
