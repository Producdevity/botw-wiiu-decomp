#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d7d9c(void* object, unsigned flags);

extern "C" void fn_021d90f0(void* object, unsigned flags) {
    teardown::destroy<fn_021d7d9c, 0, 0>(object, flags);
}

typedef float f32;

namespace {
struct OwnerTimeState {
    void* owner;
    char unknown_4[0x4C];
    f32* time;
    f32 savedTime;
};

struct TimedState {
    char unknown_0[0xE0];
    f32 time;
};
} // namespace

extern "C" void fn_021d7df4(void*);

extern "C" void fn_0344a37c(void*, float);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_021d9148(void* self) {
    OwnerTimeState* object = static_cast<OwnerTimeState*>(self);
    fn_021d7df4(self);
    TimedState* state = (TimedState*)fn_037966a8(object->owner);
    if (state != 0) {
        object->savedTime = state->time;
        fn_0344a37c(state, *object->time);
    }
}

extern "C" unsigned data_104aa1b4;

extern "C" float data_104aa1b8;

extern "C" float data_104aa1bc;

extern "C" unsigned data_104aa1c0;

extern "C" const float data_100484d8;

extern "C" const float data_100484dc;

extern "C" void fn_021d9234() {
    data_104aa1b4 = 0;
    data_104aa1b8 = data_100484d8;
    data_104aa1bc = data_100484dc;
    data_104aa1c0 = 0x8004efu;
}

extern "C" bool fn_021d9274(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d9280(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d928c(void*) { return false; }

extern "C" bool fn_021d9294(void*) { return false; }

extern "C" bool fn_021d929c(void* p) { return true; }

extern "C" bool fn_021d92a4(void* p) { return false; }

extern "C" bool fn_021d92ac(void* p) { return false; }

extern "C" bool fn_021d92b4(void*) { return true; }

extern "C" void fn_021d92bc(void*) {}

extern "C" void* fn_021d92c0(void*, void*) { return 0; }

extern "C" int fn_021d92c8(const void*) { return 0; }

extern "C" bool fn_021d92d0(void*, void*, void*) { return true; }

extern "C" void* fn_021d92d8(const void*) { return 0; }

extern "C" bool fn_021d92e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d92f4(void*) {}

extern "C" void* fn_021d92f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d9300(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104886cc, data_104886d0, data_100484b0, Pointer,
                            data_104886bc, data_104886c0, data_100484a0, Pointer, data_10488680,
                            data_1048867c, data_10048490, Token, data_10485ed4, data_10486d3c,
                            data_10048480, Token, data_10485ed0, data_10486d38, data_10048470);

extern "C" bool fn_021d9318(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
