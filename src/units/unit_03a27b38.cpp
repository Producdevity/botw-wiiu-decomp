#include "botw/teardown.h"

extern "C" int fn_03a272a4() { return 1; }

extern "C" void fn_03a28f80(void* object, unsigned flags);

extern "C" void fn_03a272ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

namespace {
struct Vtable {
    char unknown_0[0xAC];
    void (*slot_ac)(void*);
    char unknown_b0[0x3C];
    void (*slot_ec)(void*, int);
};
struct StateVtableDispatchTarget {
    char unknown_0[0x10];
    Vtable* vtable;
    char unknown_14[8];
    unsigned char state;
};
} // namespace

extern "C" int fn_03a27814(void* self) {
    StateVtableDispatchTarget* object = static_cast<StateVtableDispatchTarget*>(self);
    unsigned char state = object->state;
    switch (state) {
    case 0:
    case 2:
        object->vtable->slot_ac(self);
        object->vtable->slot_ec(self, 1);
        return 1;
    case 4:
    case 6:
        return 0;
    default:
        return 1;
    }
}

extern "C" void fn_03a27b28(void* p, unsigned char v) { *((unsigned char*)p + 28) = v; }

extern "C" void fn_03a27b30(void* p, unsigned char v) { *((unsigned char*)p + 28) = v; }
