#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221d928(void*, const void*);

extern "C" unsigned char data_100547d4[];

extern "C" void* fn_0220dca8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0221d928(storage, a);
    *(const void**)((char*)storage + 12) = data_100547d4;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_0220dd14(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100547c0;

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

extern "C" void fn_0220ddd8(void* object) {
    Pair pair;

    fn_0221da1c(object);
    pair.second = &data_10263910;
    pair.first = &data_100547c0;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_18, &pair.first);
}

typedef unsigned char u8;

namespace {
struct Node {
    unsigned char unknown_0[0xB];
    unsigned char flags;
    unsigned char unknown_c[4];
    int* state;
};
} // namespace

extern "C" int fn_0220de2c(void*);

extern "C" u8 fn_0220df3c(void* object) {
    Node* node = (Node*)object;
    s32 result = 1;
    if (!((node->flags >> 2) & 1) && (*node->state != 2 || fn_0220de2c(object) == 0)) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_0220dfe8(void*) { return false; }

extern "C" bool fn_0220dff0(void*) { return false; }

extern "C" bool fn_0220dff8(void* p) { return true; }

extern "C" bool fn_0220e000(void* p) { return false; }

extern "C" bool fn_0220e008(void* p) { return false; }

extern "C" bool fn_0220e010(void*) { return true; }

extern "C" void fn_0220e018(void*) {}

extern "C" void* fn_0220e01c(void*, void*) { return 0; }

extern "C" int fn_0220e024(const void*) { return 0; }

extern "C" bool fn_0220e02c(void*, void*, void*) { return true; }

extern "C" void* fn_0220e034(const void*) { return 0; }

extern "C" bool fn_0220e03c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220e050(void*) {}

extern "C" void* fn_0220e054(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220e05c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488b88, data_10488b8c, data_100547b0, Pointer,
                            data_10487c80, data_10487c84, data_100547a0, Pointer, data_10485ed4,
                            data_10486d3c, data_10054790, Pointer, data_10485ed0, data_10486d38,
                            data_10054780);

extern "C" bool fn_0220e064(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
