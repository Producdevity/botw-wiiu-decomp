#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

struct FlyingCharacterFreeFallBase;

extern "C" void fn_021d84e4(FlyingCharacterFreeFallBase*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1004869c;

namespace {
struct MemberPairBinder {
    char unknown_0[0x50];
    char member_50[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021d964c(void* object) {
    Pair pair;
    fn_021d84e4(static_cast<FlyingCharacterFreeFallBase*>(object));
    pair.second = &data_10263910;
    pair.first = &data_1004869c;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_50, &pair);
}

extern "C" bool fn_021d9a50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d9a5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d9a68(void* p) { return false; }

extern "C" bool fn_021d9a70(void* p) { return false; }

extern "C" bool fn_021d9a78(void* p) { return true; }

extern "C" bool fn_021d9a80(void* p) { return false; }

extern "C" bool fn_021d9a88(void* p) { return false; }

extern "C" bool fn_021d9a90(void* p) { return true; }

extern "C" void* fn_021d9a9c(void*, void*) { return 0; }

extern "C" int fn_021d9aa4(const void*) { return 0; }

extern "C" bool fn_021d9aac(void* p) { return true; }

extern "C" void* fn_021d9ab4(const void*) { return 0; }

extern "C" bool fn_021d9abc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d9ad0(void*) {}

extern "C" void* fn_021d9ad4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d9adc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104886d4, data_104886d8, data_10048650, Pointer,
                            data_10488680, data_1048867c, data_10048640, Pointer, data_10485ed4,
                            data_10486d3c, data_10048630, Pointer, data_10485ed0, data_10486d38,
                            data_10048620);

extern "C" bool fn_021d9af4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
