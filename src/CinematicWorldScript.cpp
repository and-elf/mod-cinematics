#include "CinematicManager.h"
#include "mod_cinematics_loader.h"
#include "Config.h"
#include "Player.h"
#include "ScriptMgr.h"

using namespace Cinematics;

// Drives every active session's timeline off the world tick, and wires config -> manager.
class CinematicWorldScript : public WorldScript
{
public:
    CinematicWorldScript() : WorldScript("CinematicWorldScript") { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        sCinematicMgr->SetDollyEntry(sConfigMgr->GetOption<uint32>("Cinematics.DollyEntry", 990200));
    }

    void OnUpdate(uint32 /*diff*/) override
    {
        if (!sConfigMgr->GetOption<bool>("Cinematics.Enable", false))
        {
            return;
        }
        sCinematicMgr->Update();
    }
};

// End a director's session (despawn actors + dolly, restore view) when they log out.
class CinematicPlayerScript : public PlayerScript
{
public:
    CinematicPlayerScript() : PlayerScript("CinematicPlayerScript") { }

    void OnLogout(Player* player) override
    {
        sCinematicMgr->EndSession(player->GetGUID());
    }
};

void AddCinematicWorldScripts()
{
    new CinematicWorldScript();
    new CinematicPlayerScript();
}
