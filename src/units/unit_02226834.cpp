#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021fffd0(void* object, unsigned flags);

extern "C" void fn_022264f8(void* object, unsigned flags) {
    teardown::destroy<fn_021fffd0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02200044(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1005af74;

namespace {
struct MemberPairBinder {
    char unknown_0[0x48];
    char member_48[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02226644(void* object) {
    Pair pair;

    fn_02200044(object);
    pair.second = &data_10263910;
    pair.first = &data_1005af74;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_48, &pair.first);
}

extern "C" bool fn_02226888(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02226894(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022268a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022268ac(void* p) { return false; }

extern "C" bool fn_022268b4(void* p) { return false; }

extern "C" bool fn_022268bc(void* p) { return true; }

extern "C" bool fn_022268c4(void* p) { return false; }

extern "C" bool fn_022268cc(void* p) { return false; }

extern "C" bool fn_022268d4(void* p) { return true; }

extern "C" void* fn_022268e0(void*, void*) { return 0; }

extern "C" int fn_022268e8(const void*) { return 0; }

extern "C" bool fn_022268f0(void* p) { return true; }

extern "C" void* fn_022268f8(const void*) { return 0; }

extern "C" bool fn_02226900(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02226914(void*) {}

extern "C" void* fn_02226918(const void*, unsigned int) { return 0; }

extern "C" bool fn_02226920(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104888d4, data_104888d8, data_1005af58, Pointer,
                            data_104888cc, data_104888d0, data_1005af48, Pointer, data_10485ed4,
                            data_10486d3c, data_1005af28, Pointer, data_10485ed0, data_10486d38,
                            data_1005af18);

extern "C" bool fn_02226928(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
