#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned);

extern "C" int data_1021cd78;

extern "C" void fn_02ece2b0(void* self) {
    void* object = self;
    if (object != 0 || (object = fn_0308e578(0xCU)) != 0) {
        *(int*)((char*)object + 0) = 0;
        *(int*)((char*)object + 4) = 0;
        *(int**)((char*)object + 8) = &data_1021cd78;
    }
}

extern "C" void fn_02ece2fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct State {
    unsigned char padding_0[85];
    unsigned char value;
};
struct Object {
    const State* state;
};
} // namespace

extern "C" bool fn_02ece3e4(const Object* object) {
    return object->state != 0 && object->state->value != 0;
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_03a268f0(void*);

extern "C" u8 fn_02ece428(void** objectSlot) {
    s32 result;
    void* object;

    object = *objectSlot;
    result = 0;
    if ((object != 0) && (fn_03a268f0(object) != 0)) {
        result = 1;
    }
    return result;
}
