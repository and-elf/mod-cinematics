#include "mod_cinematics_loader.h"

// Single entrypoint the AzerothCore modules loader calls (Add<dir-with-underscores>Scripts).
// Fans out to each feature's registration so features stay in their own translation units.
void Addmod_cinematicsScripts()
{
    AddCinematicWorldScripts();
    AddCinematicCommandScripts();
}
