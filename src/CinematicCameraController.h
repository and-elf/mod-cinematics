#ifndef MOD_CINEMATICS_SRC_CINEMATICCAMERACONTROLLER_H
#define MOD_CINEMATICS_SRC_CINEMATICCAMERACONTROLLER_H

#include "ports/ICameraController.h"
#include "ObjectGuid.h"

class Player;
class Creature;

namespace Cinematics
{
    class CinematicActorController;

    // Production ICameraController. The "camera" is an invisible, flying, collision-free "dolly"
    // creature; the operator's client viewpoint is bound to it via Player::SetViewpoint (far-sight),
    // so the client renders from wherever the dolly is. Moving the dolly IS moving the camera. FOV
    // and true slow-motion are not controllable server-side on 3.3.5a and are intentionally absent.
    class CinematicCameraController : public ICameraController
    {
    public:
        // dollyEntry is the creature_template for the invisible dolly (see data/sql). The actor
        // controller is needed to resolve a follow/focus ActorId to its live creature.
        CinematicCameraController(ObjectGuid operatorGuid, uint32_t dollyEntry, CinematicActorController const& actors);

        void Bind() override;
        void Release() override;
        void DollyTo(Position const& to, uint32_t durationMs, EaseKind ease) override;
        void Spline(std::vector<Position> const& points, uint32_t durationMs, EaseKind ease,
            std::optional<ActorId> const& focus) override;
        void Follow(ActorId const& target, float distance, float angle, float height, float smoothing) override;

        // Tear down the dolly and restore the operator's own view (end of session).
        void Teardown();

    private:
        Player* Operator() const;
        Creature* Dolly() const;
        Creature* EnsureDolly(); // summon on first use, at the operator's position

        ObjectGuid _operatorGuid;
        ObjectGuid _dollyGuid;
        uint32_t _dollyEntry;
        CinematicActorController const& _actors;
        bool _bound = false;
    };
}

#endif // MOD_CINEMATICS_SRC_CINEMATICCAMERACONTROLLER_H
