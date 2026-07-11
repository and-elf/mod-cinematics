#include "CinematicCameraController.h"
#include "CinematicActorController.h"
#include "Creature.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "TemporarySummon.h"

namespace Cinematics
{
    CinematicCameraController::CinematicCameraController(ObjectGuid operatorGuid, uint32_t dollyEntry,
        CinematicActorController const& actors)
        : _operatorGuid(operatorGuid), _dollyEntry(dollyEntry), _actors(actors)
    {
    }

    Player* CinematicCameraController::Operator() const
    {
        return ObjectAccessor::FindPlayer(_operatorGuid);
    }

    Creature* CinematicCameraController::Dolly() const
    {
        Player* op = Operator();
        return op && _dollyGuid ? ObjectAccessor::GetCreature(*op, _dollyGuid) : nullptr;
    }

    Creature* CinematicCameraController::EnsureDolly()
    {
        if (Creature* existing = Dolly())
        {
            return existing;
        }

        Player* op = Operator();
        if (!op)
        {
            return nullptr;
        }

        // Spawn the dolly on top of the operator, then make it a free-flying, non-colliding,
        // invisible-to-others camera rig.
        TempSummon* dolly = op->SummonCreature(_dollyEntry, *op, TEMPSUMMON_MANUAL_DESPAWN);
        if (!dolly)
        {
            return nullptr;
        }

        dolly->SetReactState(REACT_PASSIVE);
        dolly->SetImmuneToAll(true);
        dolly->SetDisableGravity(true); // free vertical movement, no falling
        dolly->SetCanFly(true);
        dolly->SetHover(true);
        dolly->SetFaction(35);
        _dollyGuid = dolly->GetGUID();
        return dolly;
    }

    void CinematicCameraController::Bind()
    {
        Player* op = Operator();
        Creature* dolly = EnsureDolly();
        if (!op || !dolly)
        {
            return;
        }

        op->SetViewpoint(dolly, true);
        _bound = true;
    }

    void CinematicCameraController::Release()
    {
        Player* op = Operator();
        Creature* dolly = Dolly();
        if (op && dolly && _bound)
        {
            op->SetViewpoint(dolly, false); // camera returns to the operator's own body
        }
        _bound = false;
    }

    void CinematicCameraController::DollyTo(Position const& to, uint32_t /*durationMs*/, EaseKind /*ease*/)
    {
        // NOTE: MovePoint uses the unit's own speed; duration/ease shaping of a straight dolly move
        // is a follow-up (translate durationMs -> a forced speed). Snap-to-path is correct for now.
        if (Creature* dolly = EnsureDolly())
        {
            dolly->GetMotionMaster()->MovePoint(0, to.x, to.y, to.z);
        }
    }

    void CinematicCameraController::Spline(std::vector<Position> const& points, uint32_t /*durationMs*/,
        EaseKind /*ease*/, std::optional<ActorId> const& focus)
    {
        Creature* dolly = EnsureDolly();
        if (!dolly || points.empty())
        {
            return;
        }

        Movement::PointsArray array;
        array.reserve(points.size());
        for (Position const& p : points)
        {
            array.emplace_back(p.x, p.y, p.z);
        }
        dolly->GetMotionMaster()->MoveSplinePath(&array);

        // If framing a subject, keep the dolly turned toward it. (Continuous re-facing during the
        // travel is a per-tick refinement; this sets the initial framing.)
        if (focus)
        {
            if (Player* op = Operator())
            {
                if (Creature* target = ObjectAccessor::GetCreature(*op, _actors.GuidOf(*focus)))
                {
                    dolly->SetFacingToObject(target);
                }
            }
        }
    }

    void CinematicCameraController::Follow(ActorId const& target, float distance, float angle,
        float /*height*/, float /*smoothing*/)
    {
        Creature* dolly = EnsureDolly();
        Player* op = Operator();
        if (!dolly || !op)
        {
            return;
        }

        // This is the "/follow"-as-camera trick: the dolly trails the subject and the bound
        // viewpoint comes along. Filmic lag (smoothing) and vertical offset (height) are applied
        // by a per-tick FollowSmoother in a later slice; MoveFollow gives the baseline tracking.
        if (Creature* subject = ObjectAccessor::GetCreature(*op, _actors.GuidOf(target)))
        {
            dolly->GetMotionMaster()->MoveFollow(subject, distance, angle);
        }
    }

    void CinematicCameraController::Teardown()
    {
        Release();
        if (Creature* dolly = Dolly())
        {
            dolly->DespawnOrUnsummon();
        }
        _dollyGuid.Clear();
    }
}
