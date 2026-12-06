#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02297638(void* p) { return (char*)p + 16; }

typedef int s32;

extern "C" void fn_0229ae48(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1006df38;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x54];
    unsigned char member_54[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022977e8(void* object) {
    TypeRecord record;

    fn_0229ae48(object);
    record.base = &data_10263910;
    record.type = &data_1006df38;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_54, &record.type);
}

extern "C" bool fn_0229795c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02297968(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02297974(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02297980(void* p) { return false; }

extern "C" bool fn_02297988(void* p) { return false; }

extern "C" bool fn_02297990(void* p) { return true; }

extern "C" bool fn_02297998(void* p) { return false; }

extern "C" bool fn_022979a0(void* p) { return false; }

extern "C" bool fn_022979a8(void* p) { return true; }

extern "C" void* fn_022979b4(void*, void*) { return 0; }

extern "C" int fn_022979bc(const void*) { return 0; }

extern "C" bool fn_022979c4(void* p) { return true; }

extern "C" void* fn_022979cc(const void*) { return 0; }

extern "C" bool fn_022979d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022979e8(void*) {}

extern "C" void* fn_022979ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_022979f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489538, data_1048953c, data_1006df0c, Token,
                            data_10489528, data_1048952c, data_1006defc, Token, data_104894f8,
                            data_104894fc, data_1006ded4, Token, data_104894f0, data_104894f4,
                            data_1006dec4, Token, data_104894e8, data_104894ec, data_1006deb4,
                            Token, data_104894e0, data_104894e4, data_1006dea4, Pointer,
                            data_10485ed4, data_10486d3c, data_1006de94, Token, data_10485ed0,
                            data_10486d38, data_1006de84);

extern "C" bool fn_022979fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
