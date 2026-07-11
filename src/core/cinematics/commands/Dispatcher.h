#ifndef MOD_CINEMATICS_CORE_COMMANDS_DISPATCHER_H
#define MOD_CINEMATICS_CORE_COMMANDS_DISPATCHER_H

#include "commands/Commands.h"

namespace Cinematics
{
    class IActorController;
    class ICameraController;
    class IStagePresenter;

    // Routes a single Command to the right controller port. This is the one place that knows the
    // Command -> port mapping, so both the timeline runtime and live GM commands share it. Pure:
    // depends only on the port interfaces, so a unit test injects fakes and asserts the routing.
    class CommandDispatcher
    {
    public:
        CommandDispatcher(IActorController& actors, ICameraController& camera, IStagePresenter& stage);

        void Dispatch(Command const& command) const;

    private:
        IActorController& _actors;
        ICameraController& _camera;
        IStagePresenter& _stage;
    };
}

#endif // MOD_CINEMATICS_CORE_COMMANDS_DISPATCHER_H
