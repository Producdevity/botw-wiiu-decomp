#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

typedef int s32;

extern "C" void fn_02232514(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004a098;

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

extern "C" void fn_021df720(void* object) {
    Pair pair;

    fn_02232514(object);
    pair.second = &data_10263910;
    pair.first = &data_1004a098;
    fn_030ea284(object, static_cast<MemberPairBinder*>(object)->member_40, &pair.first);
}

extern "C" bool fn_021df7c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021df7d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021df7e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021df7ec(void* p) { return false; }

extern "C" bool fn_021df7f4(void* p) { return false; }

extern "C" bool fn_021df7fc(void* p) { return true; }

extern "C" bool fn_021df804(void* p) { return false; }

extern "C" bool fn_021df80c(void* p) { return false; }

extern "C" bool fn_021df814(void* p) { return true; }

extern "C" void* fn_021df820(void*, void*) { return 0; }

extern "C" int fn_021df828(const void*) { return 0; }

extern "C" bool fn_021df830(void* p) { return true; }

extern "C" void* fn_021df838(const void*) { return 0; }

extern "C" bool fn_021df840(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021df854(void*) {}

extern "C" void* fn_021df858(const void*, unsigned int) { return 0; }

extern "C" bool fn_021df860(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_1004a078, Pointer,
                               data_10487b50, data_10488778, data_1004a048, Pointer, data_10485ecc,
                               data_10487120, data_10049fa8);

extern "C" bool fn_021df8e0(const void*, const RuntimeTag* other) {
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

extern "C" void fn_021df99c(void* object, unsigned flags) { destroy(object, flags); }
