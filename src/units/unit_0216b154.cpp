#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022a7ea0(void*, const void*);

extern "C" unsigned char data_1003424c[];

extern "C" void* fn_0216af84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022a7ea0(storage, a);
    *(const void**)((char*)storage + 12) = data_1003424c;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_022a7f10(void* object, unsigned flags);

extern "C" void fn_0216aff0(void* object, unsigned flags) {
    teardown::destroy<fn_022a7f10, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_022a82e0(void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10034220;

namespace {
struct MemberPairBinder {
    char unknown_0[0x18];
    char member_18[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0216b088(void* object) {
    Pair pair;

    fn_022a82e0(object);
    pair.second = &data_10263910;
    pair.first = &data_10034220;
    fn_030ea23c(object, static_cast<MemberPairBinder*>(object)->member_18, &pair.first);
}

extern "C" bool fn_0216b36c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216b378(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216b384(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216b390(void*) { return false; }

extern "C" bool fn_0216b398(void* p) { return true; }

extern "C" bool fn_0216b3a0(void* p) { return false; }

extern "C" void fn_0216b3a8(void*) {}

extern "C" void* fn_0216b3ac(void*, void*) { return 0; }

extern "C" int fn_0216b3b4(const void*) { return 0; }

extern "C" bool fn_0216b3bc(void*, void*, void*) { return true; }

extern "C" void* fn_0216b3c4(const void*) { return 0; }

extern "C" bool fn_0216b3cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216b3e0(void*) {}

extern "C" void* fn_0216b3e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216b3ec(void*, const void*) { return true; }

extern "C" bool fn_0216b3f4(void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487fb4, data_10487fb8, data_10034210, Pointer,
                            data_10487fac, data_10487fb0, data_10034200, Pointer, data_10485ed4,
                            data_10486d3c, data_100341f0, Pointer, data_10485ed0, data_10486d38,
                            data_100341e0);

extern "C" bool fn_0216b3fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
