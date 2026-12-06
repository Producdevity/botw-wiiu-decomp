#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021eb45c(void*, const void*);

extern "C" unsigned char data_1004dd7c[];

extern "C" void* fn_021edea4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021eb45c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004dd7c;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_021eb51c(void* object, unsigned flags);

extern "C" void fn_021edf10(void* object, unsigned flags) {
    teardown::destroy<fn_021eb51c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_021eb974(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004dd50;

namespace {
struct MemberPairBinder {
    char unknown_0[0x38];
    char member_38[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021edf74(void* object) {
    Pair pair;

    fn_021eb974(object);
    pair.second = &data_10263910;
    pair.first = &data_1004dd50;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_38, &pair.first);
}

extern "C" bool fn_021ee3a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ee3b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ee3bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ee3c8(void*) { return false; }

extern "C" bool fn_021ee3d0(void*) { return false; }

extern "C" bool fn_021ee3d8(void* p) { return true; }

extern "C" bool fn_021ee3e0(void* p) { return false; }

extern "C" bool fn_021ee3e8(void* p) { return false; }

extern "C" bool fn_021ee3f0(void*) { return true; }

extern "C" void fn_021ee3f8(void*) {}

extern "C" void* fn_021ee3fc(void*, void*) { return 0; }

extern "C" int fn_021ee404(const void*) { return 0; }

extern "C" bool fn_021ee40c(void*, void*, void*) { return true; }

extern "C" void* fn_021ee414(const void*) { return 0; }

extern "C" bool fn_021ee41c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ee430(void*) {}

extern "C" void* fn_021ee434(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ee43c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488910, data_1048890c, data_1004dd40, Pointer,
                            data_104888a0, data_1048889c, data_1004dd30, Pointer, data_10485ed4,
                            data_10486d3c, data_1004dd20, Pointer, data_10485ed0, data_10486d38,
                            data_1004dd10);

extern "C" bool fn_021ee444(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
