#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02201184(void*, const void*);

extern "C" unsigned char data_1004da60[];

extern "C" void* fn_021ed6ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02201184(storage, a);
    *(const void**)((char*)storage + 12) = data_1004da60;
    *(unsigned*)((char*)storage + 100) = 0;
    return storage;
}

extern "C" void fn_022012c0(void* object, unsigned flags);

extern "C" void fn_021ed758(void* object, unsigned flags) {
    teardown::destroy<fn_022012c0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02201e5c(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004da4c;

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

extern "C" void fn_021ed854(void* object) {
    Pair pair;

    fn_02201e5c(object);
    pair.second = &data_10263910;
    pair.first = &data_1004da4c;
    fn_030e9c7c(object, static_cast<MemberPairBinder*>(object)->member_64, &pair.first);
}

extern "C" unsigned data_104aaf24;

extern "C" float data_104aaf28;

extern "C" float data_104aaf2c;

extern "C" unsigned data_104aaf30;

extern "C" const float data_1004da58;

extern "C" const float data_1004da5c;

extern "C" void fn_021ed8a8() {
    data_104aaf24 = 0;
    data_104aaf28 = data_1004da58;
    data_104aaf2c = data_1004da5c;
    data_104aaf30 = 0x8004efu;
}

extern "C" bool fn_021ed8e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ed8f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ed900(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ed90c(void*) { return false; }

extern "C" bool fn_021ed914(void*) { return false; }

extern "C" bool fn_021ed91c(void* p) { return true; }

extern "C" bool fn_021ed924(void* p) { return false; }

extern "C" bool fn_021ed92c(void* p) { return false; }

extern "C" bool fn_021ed934(void*) { return true; }

extern "C" void fn_021ed93c(void*) {}

extern "C" void* fn_021ed940(void*, void*) { return 0; }

extern "C" int fn_021ed948(const void*) { return 0; }

extern "C" bool fn_021ed950(void*, void*, void*) { return true; }

extern "C" void* fn_021ed958(const void*) { return 0; }

extern "C" bool fn_021ed960(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ed974(void*) {}

extern "C" void* fn_021ed978(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ed980(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104888ec, data_104888f0, data_1004da3c, Pointer,
                            data_104888e4, data_104888e8, data_1004da2c, Pointer, data_10485ed4,
                            data_10486d3c, data_1004da1c, Pointer, data_10485ed0, data_10486d38,
                            data_1004da0c);

extern "C" bool fn_021ed988(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
