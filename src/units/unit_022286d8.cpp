#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02228904(void*, const void*);

extern "C" unsigned char data_1005b8c0[];

extern "C" void* fn_022285c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02228904(storage, a);
    *(const void**)((char*)storage + 12) = data_1005b8c0;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_02228994(void* object, unsigned flags);

extern "C" void fn_02228630(void* object, unsigned flags) {
    teardown::destroy<fn_02228994, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02228b24(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1005b8ac;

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

extern "C" void fn_02228684(void* object) {
    Pair pair;

    fn_02228b24(object);
    pair.second = &data_10263910;
    pair.first = &data_1005b8ac;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_38, &pair.first);
}

extern "C" unsigned data_104ae154;

extern "C" float data_104ae158;

extern "C" float data_104ae15c;

extern "C" unsigned data_104ae160;

extern "C" const float data_1005b8b8;

extern "C" const float data_1005b8bc;

extern "C" void fn_022286d8() {
    data_104ae154 = 0;
    data_104ae158 = data_1005b8b8;
    data_104ae15c = data_1005b8bc;
    data_104ae160 = 0x8004efu;
}

extern "C" bool fn_02228718(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02228724(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02228730(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0222873c(void*) { return false; }

extern "C" bool fn_02228744(void*) { return false; }

extern "C" bool fn_0222874c(void* p) { return true; }

extern "C" bool fn_02228754(void* p) { return false; }

extern "C" bool fn_0222875c(void* p) { return false; }

extern "C" bool fn_02228764(void*) { return true; }

extern "C" void fn_0222876c(void*) {}

extern "C" void* fn_02228770(void*, void*) { return 0; }

extern "C" int fn_02228778(const void*) { return 0; }

extern "C" bool fn_02228780(void*, void*, void*) { return true; }

extern "C" void* fn_02228788(const void*) { return 0; }

extern "C" bool fn_02228790(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022287a4(void*) {}

extern "C" void* fn_022287a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022287b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488e84, data_10488e88, data_1005b89c, Pointer,
                            data_10488e7c, data_10488e80, data_1005b88c, Pointer, data_10488978,
                            data_1048897c, data_1005b87c, Token, data_10485ed4, data_10486d3c,
                            data_1005b86c, Token, data_10485ed0, data_10486d38, data_1005b85c);

extern "C" bool fn_022287b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
