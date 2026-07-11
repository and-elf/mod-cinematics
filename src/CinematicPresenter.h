#ifndef MOD_CINEMATICS_SRC_CINEMATICPRESENTER_H
#define MOD_CINEMATICS_SRC_CINEMATICPRESENTER_H

#include "ports/IStagePresenter.h"
#include "CinematicActorController.h"
#include "Chat.h"
#include "Creature.h"
#include "ObjectAccessor.h"
#include "Player.h"

namespace Cinematics
{
    // Production IStagePresenter: a dialogue line is spoken by the actor (creature Say) when there
    // is a speaker, otherwise sent as a system message to the operator (narrator). Ambient FX and
    // audio cues will land here too as the FX vocabulary grows.
    class CinematicPresenter : public IStagePresenter
    {
    public:
        CinematicPresenter(ObjectGuid operatorGuid, CinematicActorController const& actors)
            : _operatorGuid(operatorGuid), _actors(actors)
        {
        }

        void Say(std::optional<ActorId> const& speaker, std::string const& text, uint32_t /*durationMs*/) override
        {
            Player* op = ObjectAccessor::FindPlayer(_operatorGuid);
            if (!op)
            {
                return;
            }

            if (speaker)
            {
                if (Creature* c = ObjectAccessor::GetCreature(*op, _actors.GuidOf(*speaker)))
                {
                    c->Say(text, LANG_UNIVERSAL);
                    return;
                }
            }

            // Narrator / unresolved speaker: surface to the operator so the take still reads.
            ChatHandler(op->GetSession()).PSendSysMessage("[cinematic] {}", text);
        }

    private:
        ObjectGuid _operatorGuid;
        CinematicActorController const& _actors;
    };
}

#endif // MOD_CINEMATICS_SRC_CINEMATICPRESENTER_H
