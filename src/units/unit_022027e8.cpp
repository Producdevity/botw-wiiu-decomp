#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10051dac;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02201184(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02202558(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02201184(storage, a);
    *(const void**)((char*)storage + 12) = &data_10051dac;
    void* member = (char*)storage + 100;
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

extern "C" void fn_022012c0(void* object, unsigned flags);

extern "C" void fn_022025ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022012c0, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02201e5c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10051d94;

namespace {
struct MemberPairBinder {
    char unknown_0[0x64];
    char member_64[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02202650(void* object) {
    Pair pair;

    fn_02201e5c(object);
    pair.second = &data_10263910;
    pair.first = &data_10051d94;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_64, &pair.first);
}

extern "C" unsigned data_104ac340;

extern "C" float data_104ac344;

extern "C" float data_104ac348;

extern "C" unsigned data_104ac34c;

extern "C" const float data_10051da4;

extern "C" const float data_10051da8;

extern "C" void fn_022027e8() {
    data_104ac340 = 0;
    data_104ac344 = data_10051da4;
    data_104ac348 = data_10051da8;
    data_104ac34c = 0x8004efu;
}

extern "C" bool fn_02202828(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02202834(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02202840(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220284c(void* p) { return false; }

extern "C" bool fn_02202854(void* p) { return false; }

extern "C" bool fn_0220285c(void* p) { return true; }

extern "C" bool fn_02202864(void* p) { return false; }

extern "C" bool fn_0220286c(void* p) { return false; }

extern "C" bool fn_02202874(void* p) { return true; }

extern "C" void* fn_02202880(void*, void*) { return 0; }

extern "C" int fn_02202888(const void*) { return 0; }

extern "C" bool fn_02202890(void* p) { return true; }

extern "C" void* fn_02202898(const void*) { return 0; }

extern "C" bool fn_022028a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022028b4(void*) {}

extern "C" void* fn_022028b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022028c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a84, data_10488a88, data_10051d84, Pointer,
                            data_104888e4, data_104888e8, data_10051d74, Pointer, data_10485ed4,
                            data_10486d3c, data_10051d64, Pointer, data_10485ed0, data_10486d38,
                            data_10051d54);

extern "C" bool fn_022028c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
