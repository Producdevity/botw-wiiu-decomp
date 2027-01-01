#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::ui {
namespace {

struct StateId;

struct StateVtable {
    BOTW_PAD(0x00, 0x14);
    be<u32> getId;
    BOTW_PAD(0x18, 4);
    be<u32> enter;
    BOTW_PAD(0x20, 0xc);
    be<u32> leave;
};
BOTW_CHECK_OFFSET(StateVtable, getId, 0x14);
BOTW_CHECK_OFFSET(StateVtable, enter, 0x1c);
BOTW_CHECK_OFFSET(StateVtable, leave, 0x2c);

struct State {
    gptr<StateVtable> vtable;

    const StateId* id() { return botw::abi::call<const StateId*>(vtable->getId, this); }
    void enter() { botw::abi::call<void>(vtable->enter, this); }
    void leave() { botw::abi::call<void>(vtable->leave, this); }
};

struct StateFactoryVtable {
    BOTW_PAD(0x00, 0x14);
    be<u32> create;
};
BOTW_CHECK_OFFSET(StateFactoryVtable, create, 0x14);

struct StateFactory {
    gptr<StateFactoryVtable> vtable;

    State* create(const StateId* id) { return botw::abi::call<State*>(vtable->create, this, id); }
};

struct StateController {
    gptr<StateFactory> factory;
    gptr<const StateId> pending;
    gptr<State> current;
    gptr<const StateId> previousId;
    gptr<State> previous;

    void changeState(const StateId* id) {
        pending = id;
        if (current && id) {
            previousId = current->id();
            current->leave();
            previous = current;
            current = nullptr;
        }
        if (pending) {
            current = factory->create(pending);
            current->enter();
            pending = nullptr;
        }
    }
};
BOTW_CHECK_OFFSET(StateController, pending, 4);
BOTW_CHECK_OFFSET(StateController, current, 8);
BOTW_CHECK_OFFSET(StateController, previousId, 0xc);
BOTW_CHECK_OFFSET(StateController, previous, 0x10);
BOTW_CHECK_SIZE(StateController, 0x14);

} // namespace

BOTW_EXPORT(0x03625e5c, &StateController::changeState);

} // namespace uking::ui
