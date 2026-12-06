#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0222645c(void*, const void*);

extern "C" unsigned char data_1004d8f4[];

extern "C" void* fn_021ed2e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0222645c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004d8f4;
    *(unsigned*)((char*)storage + 92) = 0;
    return storage;
}

extern "C" void fn_022264f8(void* object, unsigned flags);

extern "C" void fn_021ed350(void* object, unsigned flags) {
    teardown::destroy<fn_022264f8, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02226644(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004d8e0;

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

extern "C" void fn_021ed3b4(void* object) {
    Pair pair;

    fn_02226644(object);
    pair.second = &data_10263910;
    pair.first = &data_1004d8e0;
    fn_030e9c7c(object, static_cast<MemberPairBinder*>(object)->member_5c, &pair.first);
}

extern "C" bool fn_021ed50c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ed518(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ed524(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ed530(void*) { return false; }

extern "C" bool fn_021ed538(void*) { return false; }

extern "C" bool fn_021ed540(void* p) { return true; }

extern "C" bool fn_021ed548(void* p) { return false; }

extern "C" bool fn_021ed550(void* p) { return false; }

extern "C" bool fn_021ed558(void*) { return true; }

extern "C" void fn_021ed560(void*) {}

extern "C" void* fn_021ed564(void*, void*) { return 0; }

extern "C" int fn_021ed56c(const void*) { return 0; }

extern "C" bool fn_021ed574(void*, void*, void*) { return true; }

extern "C" void* fn_021ed57c(const void*) { return 0; }

extern "C" bool fn_021ed584(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ed598(void*) {}

extern "C" void* fn_021ed59c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ed5a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104888dc, data_104888e0, data_1004d8d0, Pointer,
                            data_104888d4, data_104888d8, data_1004d8c0, Pointer, data_104888cc,
                            data_104888d0, data_1004d8b0, Token, data_10485ed4, data_10486d3c,
                            data_1004d8a0, Token, data_10485ed0, data_10486d38, data_1004d890);

extern "C" bool fn_021ed5ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
