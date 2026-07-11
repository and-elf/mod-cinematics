#include "CinematicManager.h"
#include "mod_cinematics_loader.h"
#include "Chat.h"
#include "CommandScript.h"
#include "Optional.h"
#include "Player.h"
#include "RBAC.h"
#include <string>

using namespace Acore::ChatCommands;
using namespace Cinematics;

// Live "director's console" for slice 1: author a scene with commands (no DSL yet), record it as a
// take, and replay it deterministically. The ergonomic model is "stand where you want it, then
// issue the command" — spawns/moves/camera goto use the operator's current position.
class cinematic_commandscript : public CommandScript
{
public:
    cinematic_commandscript() : CommandScript("cinematic_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable camTable =
        {
            { "bind",    HandleCamBind,    rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "release", HandleCamRelease, rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "goto",    HandleCamGoto,    rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "follow",  HandleCamFollow,  rbac::RBAC_PERM_COMMAND_DEBUG, Console::No }
        };
        static ChatCommandTable actorTable =
        {
            { "add",   HandleActorAdd,   rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "move",  HandleActorMove,  rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "emote", HandleActorEmote, rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "face",  HandleActorFace,  rbac::RBAC_PERM_COMMAND_DEBUG, Console::No }
        };
        static ChatCommandTable recordTable =
        {
            { "start", HandleRecordStart, rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "stop",  HandleRecordStop,  rbac::RBAC_PERM_COMMAND_DEBUG, Console::No }
        };
        static ChatCommandTable cinematicTable =
        {
            { "cam",    camTable    },
            { "actor",  actorTable  },
            { "record", recordTable },
            { "play",   HandlePlay, rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "stop",   HandleStop, rbac::RBAC_PERM_COMMAND_DEBUG, Console::No },
            { "end",    HandleEnd,  rbac::RBAC_PERM_COMMAND_DEBUG, Console::No }
        };
        static ChatCommandTable commandTable =
        {
            { "cinema", cinematicTable }
        };
        return commandTable;
    }

    // ---- camera --------------------------------------------------------------------------------

    static bool HandleCamBind(ChatHandler* handler)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, CameraBind{});
        handler->PSendSysMessage("[cinema] viewpoint bound to camera dolly.");
        return true;
    }

    static bool HandleCamRelease(ChatHandler* handler)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, CameraRelease{});
        handler->PSendSysMessage("[cinema] viewpoint released.");
        return true;
    }

    static bool HandleCamGoto(ChatHandler* handler)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, CameraDollyTo{Here(p), 0, EaseKind::EaseInOut});
        handler->PSendSysMessage("[cinema] camera moved to your position.");
        return true;
    }

    static bool HandleCamFollow(ChatHandler* handler, std::string actor)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, CameraFollow{actor, 5.0f, 0.0f, 2.0f, 0.15f});
        handler->PSendSysMessage("[cinema] camera following '{}'.", actor);
        return true;
    }

    // ---- actors --------------------------------------------------------------------------------

    static bool HandleActorAdd(ChatHandler* handler, std::string actor, uint32 entry)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, SpawnActor{actor, entry, Here(p)});
        handler->PSendSysMessage("[cinema] actor '{}' (entry {}) added at your position.", actor, entry);
        return true;
    }

    static bool HandleActorMove(ChatHandler* handler, std::string actor)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, MoveActor{actor, {Here(p)}, 1.0f, false});
        handler->PSendSysMessage("[cinema] actor '{}' walking to your position.", actor);
        return true;
    }

    static bool HandleActorEmote(ChatHandler* handler, std::string actor, uint32 emoteId, Optional<bool> loop)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, ActorEmote{actor, emoteId, loop.value_or(false)});
        handler->PSendSysMessage("[cinema] actor '{}' emote {}.", actor, emoteId);
        return true;
    }

    static bool HandleActorFace(ChatHandler* handler, std::string actor, std::string target)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Emit(p, FaceActor{actor, target, std::nullopt});
        handler->PSendSysMessage("[cinema] actor '{}' facing '{}'.", actor, target);
        return true;
    }

    // ---- record / playback ---------------------------------------------------------------------

    static bool HandleRecordStart(ChatHandler* handler)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->RecordStart(p);
        handler->PSendSysMessage("[cinema] recording started — every command is now captured.");
        return true;
    }

    static bool HandleRecordStop(ChatHandler* handler, std::string name)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->RecordStop(p, name);
        handler->PSendSysMessage("[cinema] recording saved as take '{}'.", name);
        return true;
    }

    static bool HandlePlay(ChatHandler* handler, std::string name)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        if (!sCinematicMgr->PlayTake(p, name))
        {
            handler->PSendSysMessage("[cinema] no take named '{}'.", name);
            return true;
        }
        handler->PSendSysMessage("[cinema] playing take '{}'.", name);
        return true;
    }

    static bool HandleStop(ChatHandler* handler)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->Stop(p);
        handler->PSendSysMessage("[cinema] playback stopped.");
        return true;
    }

    static bool HandleEnd(ChatHandler* handler)
    {
        Player* p = handler->GetPlayer();
        if (!p) { return false; }
        sCinematicMgr->EndSession(p->GetGUID());
        handler->PSendSysMessage("[cinema] session ended — actors and camera torn down.");
        return true;
    }

private:
    static Position Here(Player* p)
    {
        return Position{p->GetPositionX(), p->GetPositionY(), p->GetPositionZ(), p->GetOrientation()};
    }
};

void AddCinematicCommandScripts()
{
    new cinematic_commandscript();
}
