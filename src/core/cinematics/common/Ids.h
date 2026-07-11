#ifndef MOD_CINEMATICS_CORE_COMMON_IDS_H
#define MOD_CINEMATICS_CORE_COMMON_IDS_H

#include <string>

namespace Cinematics
{
    // Stage names used inside a scene. The core deals only in these logical names; the adapter
    // maps an ActorId to a concrete spawned entity (ObjectGuid) at execution time. Keeping actors
    // as plain strings is what lets the entire choreography be authored, replayed and unit-tested
    // without a running server.
    using ActorId = std::string;
}

#endif // MOD_CINEMATICS_CORE_COMMON_IDS_H
