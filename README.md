# mod-cinematics

A **server-side cinematic runtime** for AzerothCore (WotLK 3.3.5a): drive in-game creatures as actors
and an invisible flying "camera dolly" (bound to your client viewpoint via far-sight) along a
deterministic timeline, to record clips — ads, feature teasers, machinima.

The camera is not a hack of the client's camera matrix; it is a real dolly the game already knows how
to render from. Moving it *is* moving the camera. Actors are passive summoned creatures, so no combat
AI ever fights your staging. Everything is replayable, which is what makes "run another take" work.

> Status: **DRAFT v0.1 / slice 1** — live GM command authoring + record/replay. JSON DSL and an
> offline LLM director are planned. See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the full
> spec, design rationale, and the honest list of engine constraints (no server-side FOV or true
> slow-motion on 3.3.5a).

## Design in one line

Pure, unit-tested engine (`src/core/cinematics/`, no AzerothCore dependency) behind injected port
interfaces; a thin adapter (`src/`) implements those ports over the live game and drives the timeline
from the world tick. You can unit-test an entire cinematic with no server running.

## Install

This is a standalone module repo, checked out into an AzerothCore tree at
`modules/mod-cinematics` (as a submodule or plain clone), then built with the core.

```bash
# import the DB content (invisible camera dolly, creature entry 990200)
# apply modules/mod-cinematics/data/sql/db-world/*.sql to acore_world (or let the updater pick it up)

# build as usual (static modules); then:
cp modules/mod-cinematics/conf/mod_cinematics.conf.dist  <config-dir>/mod_cinematics.conf
# set Cinematics.Enable = 1
```

## Quickstart (in-game, as GM)

```
.cinema actor add dk1 990001     # summon actor "dk1" (any creature entry) where you stand
.cinema cam bind                 # bind your viewpoint to the camera dolly
.cinema cam goto                 # move the camera to where you stand
.cinema cam follow dk1           # camera trails dk1 with filmic lag
.cinema actor move dk1           # dk1 walks to where you now stand
.cinema actor emote dk1 69 1     # looping emote state (id 69); omit the 1 for a one-shot
.cinema actor face dk1 dk2       # dk1 turns to face dk2

.cinema record start             # start capturing commands (timestamped)
   ... perform the shot ...
.cinema record stop myshot       # save as take "myshot"
.cinema play myshot              # deterministic replay
.cinema stop                     # stop playback
.cinema cam release              # hand the view back to your body
.cinema end                      # tear down all actors + the dolly
```

## Develop (pure core, fast TDD loop)

```bash
cmake -S tests/standalone -B build/standalone
cmake --build build/standalone -j"$(nproc)"
./build/standalone/cinematics_core_tests
```

Install the org pre-commit hook (gitleaks + core-purity + C++ lint + core tests):

```bash
ln -sf ../../tools/pre-commit .git/hooks/pre-commit
```

## Layout

```
src/core/cinematics/   pure engine (math, commands, scene, timeline, runtime, ports) — no AC headers
src/                   AC adapter: ServerClock, Cinematic{Actor,Camera}Controller, Presenter,
                       CinematicManager, World/Command scripts, loader
tests/                 GoogleTest unit tests + fakes (tests/standalone builds the core alone)
conf/  data/sql/  tools/  docs/
```
