#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022132bc(void*, const void*);

extern "C" unsigned char data_10056080[];

extern "C" void* fn_0221372c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022132bc(storage, a);
    *(const void**)((char*)storage + 12) = data_10056080;
    *(unsigned*)((char*)storage + 40) = 0;
    return storage;
}

extern "C" void fn_02213338(void* object, unsigned flags);

extern "C" void fn_02213798(void* object, unsigned flags) {
    teardown::destroy<fn_02213338, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_022134f0(void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10056070;

namespace {
struct MemberPairBinder {
    char unknown_0[0x28];
    char member_28[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_022137fc(void* object) {
    Pair pair;

    fn_022134f0(object);
    pair.second = &data_10263910;
    pair.first = &data_10056070;
    fn_030ea03c(object, static_cast<MemberPairBinder*>(object)->member_28, &pair.first);
}

extern "C" unsigned data_104ace90;

extern "C" float data_104ace94;

extern "C" float data_104ace98;

extern "C" unsigned data_104ace9c;

extern "C" const float data_10056078;

extern "C" const float data_1005607c;

extern "C" void fn_02213850() {
    data_104ace90 = 0;
    data_104ace94 = data_10056078;
    data_104ace98 = data_1005607c;
    data_104ace9c = 0x8004efu;
}

extern "C" bool fn_02213890(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221389c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022138a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022138b4(void*) { return false; }

extern "C" bool fn_022138bc(void*) { return false; }

extern "C" bool fn_022138c4(void* p) { return true; }

extern "C" bool fn_022138cc(void* p) { return false; }

extern "C" bool fn_022138d4(void* p) { return false; }

extern "C" bool fn_022138dc(void*) { return true; }

extern "C" void fn_022138e4(void*) {}

extern "C" void* fn_022138e8(void*, void*) { return 0; }

extern "C" int fn_022138f0(const void*) { return 0; }

extern "C" bool fn_022138f8(void*, void*, void*) { return true; }

extern "C" void* fn_02213900(const void*) { return 0; }

extern "C" bool fn_02213908(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221391c(void*) {}

extern "C" void* fn_02213920(const void*, unsigned int) { return 0; }

extern "C" bool fn_02213928(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488c38, data_10488c3c, data_10056060, Pointer,
                            data_10488c28, data_10488c2c, data_10056050, Pointer, data_10487c80,
                            data_10487c84, data_10056040, Token, data_10485ed4, data_10486d3c,
                            data_10056030, Token, data_10485ed0, data_10486d38, data_10056020);

extern "C" bool fn_02213930(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
