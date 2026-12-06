#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_022114e4(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1005561c;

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

extern "C" void fn_02211658(void* object) {
    Pair pair;

    fn_0221da1c(object);
    pair.second = &data_10263910;
    pair.first = &data_1005561c;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_18, &pair.first);
}

extern "C" unsigned data_104accc8;

extern "C" float data_104acccc;

extern "C" float data_104accd0;

extern "C" unsigned data_104accd4;

extern "C" const float data_10055628;

extern "C" const float data_1005562c;

extern "C" void fn_022116ac() {
    data_104accc8 = 0;
    data_104acccc = data_10055628;
    data_104accd0 = data_1005562c;
    data_104accd4 = 0x8004efu;
}

extern "C" bool fn_022116ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022116f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02211704(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02211710(void* p) { return false; }

extern "C" bool fn_02211718(void* p) { return false; }

extern "C" bool fn_02211720(void* p) { return true; }

extern "C" bool fn_02211728(void* p) { return false; }

extern "C" bool fn_02211730(void* p) { return false; }

extern "C" bool fn_02211738(void* p) { return true; }

extern "C" void* fn_02211744(void*, void*) { return 0; }

extern "C" int fn_0221174c(const void*) { return 0; }

extern "C" bool fn_02211754(void* p) { return true; }

extern "C" void* fn_0221175c(const void*) { return 0; }

extern "C" bool fn_02211764(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02211778(void*) {}

extern "C" void* fn_0221177c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02211784(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488bf0, data_10488bf4, data_100555f8, Pointer,
                            data_10487c80, data_10487c84, data_100555e8, Pointer, data_10485ed4,
                            data_10486d3c, data_100555d8, Pointer, data_10485ed0, data_10486d38,
                            data_100555c8);

extern "C" bool fn_0221178c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
