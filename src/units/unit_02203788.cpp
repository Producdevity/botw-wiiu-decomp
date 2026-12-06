#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100522e0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0221d928(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02203574(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0221d928(storage, a);
    *(const void**)((char*)storage + 12) = &data_100522e0;
    void* member = (char*)storage + 24;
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

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02203608(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0221d998, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100522cc;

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

extern "C" void fn_02203734(void* object) {
    Pair pair;

    fn_0221da1c(object);
    pair.second = &data_10263910;
    pair.first = &data_100522cc;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_18, &pair.first);
}

extern "C" unsigned data_104ac3a4;

extern "C" float data_104ac3a8;

extern "C" float data_104ac3ac;

extern "C" unsigned data_104ac3b0;

extern "C" const float data_100522d8;

extern "C" const float data_100522dc;

extern "C" void fn_02203788() {
    data_104ac3a4 = 0;
    data_104ac3a8 = data_100522d8;
    data_104ac3ac = data_100522dc;
    data_104ac3b0 = 0x8004efu;
}

extern "C" bool fn_022037c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022037d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022037e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022037ec(void* p) { return false; }

extern "C" bool fn_022037f4(void* p) { return false; }

extern "C" bool fn_022037fc(void* p) { return true; }

extern "C" bool fn_02203804(void* p) { return false; }

extern "C" bool fn_0220380c(void* p) { return false; }

extern "C" bool fn_02203814(void* p) { return true; }

extern "C" void* fn_02203820(void*, void*) { return 0; }

extern "C" int fn_02203828(const void*) { return 0; }

extern "C" bool fn_02203830(void* p) { return true; }

extern "C" void* fn_02203838(const void*) { return 0; }

extern "C" bool fn_02203840(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02203854(void*) {}

extern "C" void* fn_02203858(const void*, unsigned int) { return 0; }

extern "C" bool fn_02203860(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488aa4, data_10488aa8, data_100522bc, Pointer,
                            data_10487c80, data_10487c84, data_100522ac, Pointer, data_10485ed4,
                            data_10486d3c, data_1005229c, Pointer, data_10485ed0, data_10486d38,
                            data_1005228c);

extern "C" bool fn_02203868(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
