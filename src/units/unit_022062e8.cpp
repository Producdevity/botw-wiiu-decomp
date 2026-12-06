#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_02205f94(void* p) { return *((unsigned char*)p + 88); }

extern "C" void fn_0221d998(void*, unsigned);

extern "C" void fn_02443aa4(void*, int);

extern "C" void fn_0308e6d0(void*);

namespace {
struct SingleBlockOwner {
    char unknown_0[0x1C];
    char block_1c[1];
};
} // namespace

extern "C" void fn_02206014(void* object, int flags) {
    if (object != 0) {
        fn_02443aa4(static_cast<SingleBlockOwner*>(object)->block_1c, 2);
        fn_0221d998(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0220633c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02206348(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02206354(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02206360(void* p) { return false; }

extern "C" bool fn_02206368(void* p) { return false; }

extern "C" bool fn_02206370(void* p) { return true; }

extern "C" bool fn_02206378(void* p) { return false; }

extern "C" bool fn_02206380(void* p) { return false; }

extern "C" bool fn_02206388(void* p) { return true; }

extern "C" void* fn_02206394(void*, void*) { return 0; }

extern "C" int fn_0220639c(const void*) { return 0; }

extern "C" bool fn_022063a4(void* p) { return true; }

extern "C" void* fn_022063ac(const void*) { return 0; }

extern "C" bool fn_022063b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022063c8(void*) {}

extern "C" void* fn_022063cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022063d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488acc, data_10488ad0, data_10052ad0, Pointer,
                            data_10487c80, data_10487c84, data_10052ac0, Pointer, data_10485ed4,
                            data_10486d3c, data_10052ab0, Pointer, data_10485ed0, data_10486d38,
                            data_10052aa0);

extern "C" bool fn_022063dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
