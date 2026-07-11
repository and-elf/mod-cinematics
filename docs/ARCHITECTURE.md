# mod-cinematics — Architecture & Specification

Status: **DRAFT v0.1** · Target: AzerothCore (WotLK 3.3.5a) · Build: C++20, CMake, GoogleTest

This is the authoritative spec. Per the project workflow: **spec → tests → code**. No implementation
lands before its spec section and its failing test exist. When requirements change, this document is
updated first, then tests, then code.

---

## 1. Purpose & Scope

A **server-side cinematic runtime** embedded in a WotLK server: it drives in-game actors and a
"camera" to record clips (ads, feature teasers, machinima) deterministically. The creative direction
(what shot, what pacing) is expressed as structured data; the server turns that data into precise,
replayable in-world execution.

Three layers, cleanly separated:

```
        🧠 (offline) LLM Director  →  Cinematic Script (JSON DSL)      [future, not in core]
                                            │
                                            ▼
        🎮 Cinematic Runtime  ── timeline ──►  actors + camera + dialogue
                                            │
                                            ▼
                              🎥 client-side recording (OBS on the operator)
```

**In scope (this module):** the runtime — a deterministic timeline engine, an actor/puppet
controller, a camera controller, a dialogue/FX presenter, live GM authoring, and take record/replay.
Later: a JSON DSL loader that compiles to the same command timeline.

**Out of scope:** the LLM (runs offline, emits DSL files the module reads — never embedded in the
server); the recorder itself (the operator's client + OBS); true post-production.

### 1.1 Honest engine constraints (WotLK 3.3.5a)

These shaped the design and are called out so nobody re-litigates them:

- **Camera FOV / lens** — not server-controllable. `cameraFov` is a clamped client CVar. Dolly-zoom
  and lens changes are an operator/post concern; the camera port deliberately has no FOV verb.
- **Animations** — limited to *emotes*: one-shot (`HandleEmoteCommand`) or persistent emote-state
  (`UNIT_NPC_EMOTESTATE`), stand-states, and movement-driven walk/run. There is no arbitrary
  "play animation frame N". `ActorEmote.emoteId` is a raw client emote id.
- **Slow-motion** — no true time dilation. Only actor *movement speed* can be slowed; real slowmo is
  post-production. The runtime has no slowmo verb.
- **First-person** — `SetViewpoint` renders from the dolly's position, not a head bone. Good enough
  for POV; it is a dolly parked on the actor, not a true head-cam.

---

## 2. Core Architectural Principle: Pure-Core / Adapter Split

(Mirrors `mod-branded-mercenary`.) All engine logic lives in dependency-free C++20 under
`src/core/cinematics/` that knows nothing about AzerothCore — it operates on plain structs
(`Position`, `Command`, `Scene`) and calls injected port interfaces. The `src/` adapter is thin: it
implements the ports over the live game and drives the runtime from the world tick.

```
        ┌────────────────────────────────────────────────────┐
        │  worldserver (Player*, Creature*, MotionMaster, DB)  │
        └───────────────┬───────────────────▲──────────────────┘
          read/summon    │                   │  SetViewpoint / MovePoint / emote
                         ▼                   │
        ┌────────────────────────────────────────────────────┐
        │  src/  ADAPTERS  (port impls, ScriptObjects, manager)│  ← integration-tested (few)
        └───────────────┬───────────────────▲──────────────────┘
             Command     │                   │  port calls
                         ▼                   │
        ┌────────────────────────────────────────────────────┐
        │  src/core/cinematics/  PURE LOGIC (no AC includes)   │  ← unit-tested (most), instant
        └────────────────────────────────────────────────────┘
```

**Dependency injection:** the core receives external capabilities — a millisecond clock (`IClock`)
and three controller ports — as injected interfaces, never globals. Tests inject a `FakeClock` and
recording fakes and assert the exact command stream. A whole cinematic is unit-tested with no server.

`core-purity.sh` (a pre-commit gate) enforces that nothing under `src/core/` includes an AzerothCore
header. `modules/CMakeLists.txt` collects `src/**` recursively, so there is no per-module
`CMakeLists.txt`; the standalone fast test build lives in `tests/standalone/`.

---

## 3. The Camera — dolly + far-sight

The camera is **not** a second logged-in account. It is an invisible, flying, collision-free
**dolly creature** (entry `Cinematics.DollyEntry`, shipped in `data/sql`). The operator's own client
viewpoint is bound to it with `Player::SetViewpoint(dolly, true)` — WoW's native far-sight. Rendering
happens from wherever the dolly is; the operator's body stays parked safely offstage.

Why this beats a camera-player: no extra account, movement is **server-authoritative** (hence
deterministic and replayable), and one operator can instantly cut between multiple dollies by
re-pointing the viewpoint.

Camera verbs (`ICameraController`): `Bind` / `Release`, `DollyTo` (eased move to a point),
`Spline` (Catmull-Rom path, optional focus actor), `Follow` (trail an actor with filmic lag). Follow
lag and vertical framing use the pure `FollowSmoother` (frame-rate-independent exponential smoothing).

---

## 4. Actors — passive creature puppets

Actors default to **summoned creatures**, not combat bots: a `TempSummon` set to `REACT_PASSIVE`,
immune, friendly faction, so no AI ever fights the timeline. They are addressed by a logical string
`ActorId`; the adapter maps that to the spawned `ObjectGuid` (GUIDs stored, never raw pointers, per
project rules). Verbs (`IActorController`): `Spawn`, `Despawn`, `Move` (waypoint path, walk/run,
speed), `FacePosition` / `FaceTarget`, `Emote`, `SetSpeed`.

Player-model actors (for gear/transmog showcases) are a **future** actor type behind the same port;
v1 is creatures-only.

---

## 5. Timeline engine

- `Command` (`commands/Commands.h`) — the engine-agnostic IR; a `std::variant` of every action.
- `Scene` — `{name, durationMs, vector<TimedCommand>}`; a `TimedCommand` is a command plus its
  scene-relative millisecond.
- `Scheduler` — a monotonic cursor; `Advance(elapsedMs)` returns every not-yet-fired command due by
  `elapsedMs`, in order, catching up across laggy ticks without dropping a beat.
- `CommandDispatcher` — the single Command → port routing (`std::visit`).
- `CinematicRuntime` — plays a `Scene`: reads the injected clock, computes elapsed, dispatches due
  commands each `Update()`. Pure and fully unit-tested (`RuntimeTest`).

---

## 6. Authoring — v1 live commands, then DSL

**v1 (this slice): live GM commands, no DSL.** The director stages the shot in-world and records it:

```
.cinema actor add dk1 990001     # summon actor "dk1" (any creature entry) where you stand
.cinema cam bind                 # bind your viewpoint to the dolly
.cinema cam follow dk1           # camera trails dk1
.cinema actor move dk1           # dk1 walks to where you now stand
.cinema actor emote dk1 69 1     # looping emote (state)
.cinema record start             # capture every subsequent command with timestamps
   ... perform the shot ...
.cinema record stop icecrown_ad  # save as a replayable take
.cinema play icecrown_ad         # deterministic replay
.cinema end                      # tear down actors + dolly, restore view
```

`SceneRecorder` timestamps live commands relative to `record start`, yielding a `Scene` that
`.cinema play` replays exactly. This is the same `Scene` the DSL will produce — the recorder is the
bridge from "live authoring" to "structured take".

**v2: JSON DSL.** Canonical, schema-validated JSON compiles (offline or on load) to a `Scene`. JSON
is chosen over YAML for reliable LLM generation and strict validation. Sketch:

```json
{
  "scene": "icecrown_ad",
  "durationMs": 24000,
  "timeline": [
    { "at": 0,    "spawn":  { "id": "dk1", "entry": 990001, "at": [x, y, z, o] } },
    { "at": 0,    "camera": { "bind": true } },
    { "at": 2000, "camera": { "follow": "dk1", "distance": 5, "smoothing": 0.2 } },
    { "at": 6000, "say":    { "actor": "dk1", "text": "Only death can stop us." } }
  ]
}
```

**v3 (optional): LLM director.** Offline, translates marketing intent ("make the armor look premium,
minimal dialogue, high impact") into the DSL above. Never runs inside the server.

---

## 7. Roadmap

| Slice | Deliverable | State |
|-------|-------------|-------|
| 1 | Pure core (timeline, math, ports) + live GM command runtime + camera dolly + creature actors + take record/replay | **this scaffold** |
| 2 | JSON DSL loader → `Scene`; scene files under `data/`; `.cinema load <file>` | planned |
| 3 | Eased/duration-shaped dolly moves; per-tick follow smoothing + height; continuous focus facing | planned |
| 4 | FX/audio cues; multi-camera passes (re-run deterministic take with a different camera track) | planned |
| 5 | Player-model actors (gear/transmog showcases) | planned |
| 6 | Offline LLM director → DSL | optional |

---

## 8. Testing

Pure core is TDD'd via `tests/standalone` (GoogleTest, fetches gtest 1.12.1, builds in seconds):

```bash
cmake -S modules/mod-cinematics/tests/standalone -B <build>
cmake --build <build> && <build>/cinematics_core_tests
```

`RuntimeTest` plays a full demo scene forward against fakes and asserts the command stream —
choreography is verified with no server running. The adapter (`src/*.cpp`) is exercised only in the
full worldserver build and in-game.
