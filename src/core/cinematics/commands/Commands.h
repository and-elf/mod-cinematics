#ifndef MOD_CINEMATICS_CORE_COMMANDS_COMMANDS_H
#define MOD_CINEMATICS_CORE_COMMANDS_COMMANDS_H

#include "common/Ids.h"
#include "common/Vec3.h"
#include "math/Easing.h"
#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace Cinematics
{
    // The intermediate representation of everything a cinematic can do. The DSL (later) and the
    // live GM commands (now) both lower to these plain-data commands; the timeline schedules them;
    // the dispatcher routes each to a controller port. Deliberately engine-agnostic: no ObjectGuid,
    // no spell ids beyond raw integers, so the whole set is trivially constructed in a unit test.

    // ---- Actor commands -----------------------------------------------------------------------

    struct SpawnActor
    {
        ActorId id;
        uint32_t creatureEntry = 0; // world DB creature_template entry to summon as the puppet
        Position at;
    };

    struct DespawnActor
    {
        ActorId id;
    };

    struct MoveActor
    {
        ActorId id;
        std::vector<Position> path; // one or more waypoints; single point == move-to
        float speedRate = 1.0f;     // multiplier on the actor's base move speed
        bool run = false;           // false = walk animation, true = run animation
    };

    struct FaceActor
    {
        ActorId id;
        std::optional<ActorId> target; // face another actor...
        std::optional<Position> point; // ...or a fixed point (exactly one is set)
    };

    // Animation control is limited on 3.3.5a to emotes: `loop` picks the mechanism —
    // false => one-shot (HandleEmoteCommand), true => persistent emote state (UNIT_NPC_EMOTESTATE).
    struct ActorEmote
    {
        ActorId id;
        uint32_t emoteId = 0;
        bool loop = false;
    };

    struct ActorSetSpeed
    {
        ActorId id;
        float speedRate = 1.0f;
    };

    // ---- Camera commands ----------------------------------------------------------------------
    // The camera is an invisible flying "dolly" creature; the operator's client viewpoint is bound
    // to it via far-sight. These commands drive that dolly.

    struct CameraBind {};    // bind the operator's viewpoint to the dolly (start of a shot)
    struct CameraRelease {}; // hand the viewpoint back to the operator's own body (cut to black)

    struct CameraDollyTo
    {
        Position to;
        uint32_t durationMs = 0; // 0 == snap
        EaseKind ease = EaseKind::EaseInOut;
    };

    struct CameraSpline
    {
        std::vector<Position> points;
        uint32_t durationMs = 0;
        EaseKind ease = EaseKind::Linear;
        std::optional<ActorId> focus; // if set, the dolly faces this actor while travelling
    };

    struct CameraFollow
    {
        ActorId target;
        float distance = 5.0f;
        float angle = 0.0f;      // radians, relative to the target's back
        float height = 2.0f;     // vertical offset of the dolly above the target
        float smoothing = 0.15f; // FollowSmoother lag; 0 == rigid
    };

    // ---- Presentation -------------------------------------------------------------------------

    struct Dialogue
    {
        std::optional<ActorId> speaker; // nullopt == narrator/system line
        std::string text;
        uint32_t durationMs = 0; // hint for how long the line stays up (adapter may ignore)
    };

    using Command = std::variant<
        SpawnActor, DespawnActor, MoveActor, FaceActor, ActorEmote, ActorSetSpeed,
        CameraBind, CameraRelease, CameraDollyTo, CameraSpline, CameraFollow,
        Dialogue>;
}

#endif // MOD_CINEMATICS_CORE_COMMANDS_COMMANDS_H
