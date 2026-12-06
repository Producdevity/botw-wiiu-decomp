#include "botw/ghs_intrinsics.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_02e8df84(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* data_104698d4;

extern "C" void* data_104698d0;

extern "C" void fn_02e8e0d0() {
    if (data_104698d4) {
        void* p = data_104698d4;
        data_104698d4 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_104698d0) {
            void* q = data_104698d0;
            (*(void (**)(void*, int))(*(char**)((char*)q + 48) + 12))(q, 3);
        }
        data_104698d0 = 0;
    }
}

extern "C" void fn_02e8e164(void* object) {
    *(int*)((char*)object + 16) = 1;
    *(unsigned char*)((char*)object + 32) = 0;
}

extern "C" void fn_02e8e178(void* object) {
    *(int*)((char*)object + 16) = 1;
    *(unsigned char*)((char*)object + 32) = 0;
}

typedef int s32;

extern "C" void fn_02e8eb14(void*, int, int);

extern "C" void fn_02f74348(int);

namespace {
struct StateTransitionTarget {
    char unknown_0[0x10];
    s32 state;
};
} // namespace

extern "C" void fn_02e8ef2c(void* self) {
    StateTransitionTarget* object = static_cast<StateTransitionTarget*>(self);
    s32 old_state;
    s32 new_state;

    old_state = object->state;
    object->state = 3;
    fn_02f74348(3);
    new_state = object->state;
    fn_02e8eb14(object, new_state, new_state - old_state);
}

extern "C" void fn_02e8f270(void*, int);

extern "C" void fn_02e8f64c(int value) { fn_02e8f270((void*)value, 0); }
