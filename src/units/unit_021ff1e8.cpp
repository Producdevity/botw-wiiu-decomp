#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_021feefc(void* p) {
    char* object = (char*)p + 40;
    void* const* vtable = *(void* const* const*)((char*)p + 44);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" int data_10051278;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0222645c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021fef3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0222645c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10051278;
    void* member = (char*)storage + 92;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_022264f8(void* object, unsigned flags);

extern "C" void fn_021fefd0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022264f8, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02226644(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10051260;

namespace {
struct MemberPairBinder {
    char unknown_0[0x5C];
    char member_5c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021ff034(void* object) {
    Pair pair;

    fn_02226644(object);
    pair.second = &data_10263910;
    pair.first = &data_10051260;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_5c, &pair.first);
}

extern "C" bool fn_021ff23c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ff248(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ff254(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ff260(void* p) { return false; }

extern "C" bool fn_021ff268(void* p) { return false; }

extern "C" bool fn_021ff270(void* p) { return true; }

extern "C" bool fn_021ff278(void* p) { return false; }

extern "C" bool fn_021ff280(void* p) { return false; }

extern "C" bool fn_021ff288(void* p) { return true; }

extern "C" void* fn_021ff294(void*, void*) { return 0; }

extern "C" int fn_021ff29c(const void*) { return 0; }

extern "C" bool fn_021ff2a4(void* p) { return true; }

extern "C" void* fn_021ff2ac(const void*) { return 0; }

extern "C" bool fn_021ff2b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ff2c8(void*) {}

extern "C" void* fn_021ff2cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ff2d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488a64, data_10488a68, data_10051250, Pointer,
                            data_104888d4, data_104888d8, data_10051240, Pointer, data_104888cc,
                            data_104888d0, data_10051230, Token, data_10485ed4, data_10486d3c,
                            data_10051220, Token, data_10485ed0, data_10486d38, data_10051210);

extern "C" bool fn_021ff2dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
