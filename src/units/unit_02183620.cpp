#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_020deda0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100389f8;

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

extern "C" void fn_0218350c(void* object) {
    Pair pair;

    fn_020deda0(object);
    pair.second = &data_10263910;
    pair.first = &data_100389f8;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_38, &pair.first);
}

extern "C" unsigned data_104a5dac;

extern "C" float data_104a5db0;

extern "C" float data_104a5db4;

extern "C" unsigned data_104a5db8;

extern "C" const float data_10038a04;

extern "C" const float data_10038a08;

extern "C" void fn_02183620() {
    data_104a5dac = 0;
    data_104a5db0 = data_10038a04;
    data_104a5db4 = data_10038a08;
    data_104a5db8 = 0x8004efu;
}

extern "C" void* fn_02183660(void* p) { return (char*)p + 60; }

extern "C" bool fn_02183668(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02183674(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02183680(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218368c(void* p) { return false; }

extern "C" bool fn_02183694(void* p) { return false; }

extern "C" bool fn_0218369c(void* p) { return true; }

extern "C" bool fn_021836a4(void* p) { return false; }

extern "C" bool fn_021836ac(void* p) { return true; }

extern "C" void* fn_021836b8(void*, void*) { return 0; }

extern "C" int fn_021836c0(const void*) { return 0; }

extern "C" bool fn_021836c8(void* p) { return true; }

extern "C" void* fn_021836d0(const void*) { return 0; }

extern "C" bool fn_021836d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021836ec(void*) {}

extern "C" void* fn_021836f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021836f8(void*, const void*) { return true; }

extern "C" bool fn_02183700(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488158, data_1048815c, data_100389e8, Pointer,
                            data_10487654, data_10487658, data_100389d8, Pointer, data_10486d78,
                            data_10486e2c, data_100389c8, Token, data_10485ed4, data_10486d3c,
                            data_100389b8, Token, data_10485ed0, data_10486d38, data_100389a8);

extern "C" bool fn_02183708(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
