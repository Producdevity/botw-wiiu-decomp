#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0215fd04(const unsigned char*) { return false; }

extern "C" int data_10031b7c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0215fd0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023fe8ec(storage, a);
    *(const void**)((char*)storage + 12) = &data_10031b7c;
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

extern "C" bool fn_0215fda0(void* p) { return true; }

extern "C" void fn_023fe96c(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_0215fe28(void* object) {
    fn_023fe96c(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

typedef int s32;

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10031b6c;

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

extern "C" void fn_0215fe78(void* object) {
    Pair pair;

    fn_023fea2c(object);
    pair.second = &data_10263910;
    pair.first = &data_10031b6c;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_18, &pair.first);
}

extern "C" bool fn_0215ff20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215ff2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215ff38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215ff44(void* p) { return false; }

extern "C" bool fn_0215ff4c(void* p) { return false; }

extern "C" bool fn_0215ff54(void* p) { return true; }

extern "C" bool fn_0215ff5c(void* p) { return false; }

extern "C" bool fn_0215ff64(void* p) { return false; }

extern "C" bool fn_0215ff6c(void* p) { return true; }

extern "C" void* fn_0215ff78(void*, void*) { return 0; }

extern "C" int fn_0215ff80(const void*) { return 0; }

extern "C" bool fn_0215ff88(void* p) { return true; }

extern "C" void* fn_0215ff90(const void*) { return 0; }

extern "C" bool fn_0215ff98(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215ffac(void*) {}

extern "C" void* fn_0215ffb0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215ffb8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487ed0, data_10487ed4, data_10031b58, Pointer,
                            data_10487388, data_10487384, data_10031b48, Pointer, data_10487130,
                            data_10487158, data_10031b38, Token, data_10485ed4, data_10486d3c,
                            data_10031b28, Token, data_10485ed0, data_10486d38, data_10031b18);

extern "C" bool fn_0215ffc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
