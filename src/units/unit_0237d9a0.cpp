#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0237c9cc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0237ca20(void* p) { return true; }

struct AxisOffset {
    char unknown_0[16];
    const unsigned* axis;
    char unknown_14[16];
    const float* base;
    const float* offset;
};

extern "C" float fn_0237cc68(const AxisOffset* self) {
    switch (*self->axis) {
    case 0:
        return self->base[1] + self->offset[0];
    case 1:
        return self->base[1] + self->offset[1];
    case 2: {
        float base = self->base[1];
        base += self->offset[2];
        return base;
    }
    default:
        return self->base[1];
    }
}

extern "C" bool fn_0237dbe8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0237dbf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0237dc00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237dc0c(void* p) { return false; }

extern "C" bool fn_0237dc14(void* p) { return false; }

extern "C" bool fn_0237dc1c(void* p) { return true; }

extern "C" bool fn_0237dc24(void* p) { return false; }

extern "C" bool fn_0237dc2c(void* p) { return false; }

extern "C" bool fn_0237dc34(void* p) { return true; }

extern "C" void* fn_0237dc40(void*, void*) { return 0; }

extern "C" int fn_0237dc48(const void*) { return 0; }

extern "C" bool fn_0237dc50(void* p) { return true; }

extern "C" void* fn_0237dc58(const void*) { return 0; }

extern "C" bool fn_0237dc60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0237dc74(void*) {}

extern "C" void* fn_0237dc78(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237dc80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a28c, data_1048a288, data_10093a90, Token,
                            data_10485ed4, data_10486d3c, data_10093a70, Token, data_10485ed0,
                            data_10486d38, data_10093a60);

extern "C" bool fn_0237dc88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
