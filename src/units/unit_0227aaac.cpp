#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021329d8(void* object, unsigned flags);

extern "C" void fn_0227a824(void* object, unsigned flags) {
    teardown::destroy<fn_021329d8, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02133554(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1006ab08;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0xF4];
    unsigned char member_f4[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0227aa58(void* object) {
    TypeRecord record;

    fn_02133554(object);
    record.base = &data_10263910;
    record.type = &data_1006ab08;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_f4, &record.type);
}

extern "C" unsigned data_104b24f4;

extern "C" float data_104b24f8;

extern "C" float data_104b24fc;

extern "C" unsigned data_104b2500;

extern "C" const float data_1006ab14;

extern "C" const float data_1006ab18;

extern "C" void fn_0227aaac() {
    data_104b24f4 = 0;
    data_104b24f8 = data_1006ab14;
    data_104b24fc = data_1006ab18;
    data_104b2500 = 0x8004efu;
}

extern "C" bool fn_0227aaec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227aaf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227ab04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227ab10(void* p) { return false; }

extern "C" bool fn_0227ab18(void* p) { return true; }

extern "C" bool fn_0227ab20(void* p) { return false; }

extern "C" bool fn_0227ab28(void* p) { return false; }

extern "C" void* fn_0227ab34(void*, void*) { return 0; }

extern "C" int fn_0227ab3c(const void*) { return 0; }

extern "C" bool fn_0227ab44(void* p) { return true; }

extern "C" void* fn_0227ab4c(const void*) { return 0; }

extern "C" bool fn_0227ab54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227ab68(void*) {}

extern "C" void* fn_0227ab6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227ab74(void*, const void*) { return true; }

extern "C" bool fn_0227ab84(void* p) { return true; }

extern "C" void* fn_0227ab8c(void* p) { return (char*)p + 56; }

extern "C" bool fn_0227aba4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104893c0, data_104893c4, data_1006aad4, Pointer,
                            data_10487b60, data_10487b64, data_1006aac4, Pointer, data_10485ed4,
                            data_10486d3c, data_1006aab4, Pointer, data_10485ed0, data_10486d38,
                            data_1006aaa4);

extern "C" bool fn_0227abac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
