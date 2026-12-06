#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0229ac90(void* p) { return false; }

extern "C" void fn_02297c74(void* object, unsigned flags);

extern "C" void fn_0229ade4(void* object, unsigned flags) {
    teardown::destroy<fn_02297c74, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02297e04(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1006ef14;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x2C];
    unsigned char member_2c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0229ae48(void* object) {
    TypeRecord record;

    fn_02297e04(object);
    record.base = &data_10263910;
    record.type = &data_1006ef14;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_2c, &record.type);
}

extern "C" unsigned data_104b2a10;

extern "C" float data_104b2a14;

extern "C" float data_104b2a18;

extern "C" unsigned data_104b2a1c;

extern "C" const float data_1006ef1c;

extern "C" const float data_1006ef20;

extern "C" void fn_0229aed8() {
    data_104b2a10 = 0;
    data_104b2a14 = data_1006ef1c;
    data_104b2a18 = data_1006ef20;
    data_104b2a1c = 0x8004efu;
}

extern "C" bool fn_0229af18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229af24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229af30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229af3c(void* p) { return false; }

extern "C" bool fn_0229af44(void* p) { return false; }

extern "C" bool fn_0229af4c(void* p) { return true; }

extern "C" bool fn_0229af54(void* p) { return false; }

extern "C" bool fn_0229af5c(void* p) { return false; }

extern "C" bool fn_0229af64(void* p) { return true; }

extern "C" void* fn_0229af70(void*, void*) { return 0; }

extern "C" int fn_0229af78(const void*) { return 0; }

extern "C" bool fn_0229af80(void* p) { return true; }

extern "C" void* fn_0229af88(const void*) { return 0; }

extern "C" bool fn_0229af90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229afa4(void*) {}

extern "C" void* fn_0229afa8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229afb0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0229afb8, Token, data_10489528, data_1048952c,
                            data_1006eeec, Token, data_104894f8, data_104894fc, data_1006ee94,
                            Pointer, data_104894f0, data_104894f4, data_1006ee84, Token,
                            data_104894e8, data_104894ec, data_1006ee74, Token, data_104894e0,
                            data_104894e4, data_1006ee64, Pointer, data_10485ed4, data_10486d3c,
                            data_1006ee54, Token, data_10485ed0, data_10486d38, data_1006ee44);

extern "C" bool fn_0229afb8(const void*, const RuntimeTag* other) {
    return RuntimeType_0229afb8::isDerivedFrom(other);
}
