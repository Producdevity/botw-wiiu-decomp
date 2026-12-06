#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

typedef int s32;

extern "C" void fn_0245da40(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004a2a0;

namespace {
struct MemberPairBinder {
    char unknown_0[0x40];
    char member_40[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021e00a0(void* object) {
    Pair pair;

    fn_0245da40(object);
    pair.second = &data_10263910;
    pair.first = &data_1004a2a0;
    fn_030ea284(object, static_cast<MemberPairBinder*>(object)->member_40, &pair.first);
}

extern "C" unsigned data_104aa81c;

extern "C" float data_104aa820;

extern "C" float data_104aa824;

extern "C" unsigned data_104aa828;

extern "C" const float data_1004a2b0;

extern "C" const float data_1004a2b4;

extern "C" void fn_021e00f4() {
    data_104aa81c = 0;
    data_104aa820 = data_1004a2b0;
    data_104aa824 = data_1004a2b4;
    data_104aa828 = 0x8004efu;
}

extern "C" bool fn_021e0134(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e0140(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e014c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e0158(void* p) { return false; }

extern "C" bool fn_021e0160(void* p) { return false; }

extern "C" bool fn_021e0168(void* p) { return true; }

extern "C" bool fn_021e0170(void* p) { return false; }

extern "C" bool fn_021e0178(void* p) { return false; }

extern "C" bool fn_021e0180(void* p) { return true; }

extern "C" void* fn_021e018c(void*, void*) { return 0; }

extern "C" int fn_021e0194(const void*) { return 0; }

extern "C" bool fn_021e019c(void* p) { return true; }

extern "C" void* fn_021e01a4(const void*) { return 0; }

extern "C" bool fn_021e01ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e01c0(void*) {}

extern "C" void* fn_021e01c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e01cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_1004a280, Pointer,
                               data_10487b50, data_10488778, data_1004a250, Pointer, data_10485ecc,
                               data_10487120, data_1004a1b0);

extern "C" bool fn_021e024c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x1C), 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_021e0308(void* object, unsigned flags) { destroy(object, flags); }
