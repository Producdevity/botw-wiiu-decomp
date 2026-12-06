#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_032689ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032689b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032689c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032689d0(void*) { return false; }

extern "C" bool fn_032689d8(void*) { return false; }

extern "C" bool fn_032689e0(void* p) { return true; }

extern "C" bool fn_032689e8(void*, void*) { return true; }

extern "C" bool fn_032689f0(void* p) { return false; }

extern "C" bool fn_032689f8(void* p) { return false; }

extern "C" bool fn_03268a00(void*) { return true; }

extern "C" void fn_03268a08(void*) {}

extern "C" void* fn_03268a0c(void*, void*) { return 0; }

extern "C" int fn_03268a14(const void*) { return 0; }

extern "C" bool fn_03268a1c(void*, void*, void*) { return true; }

extern "C" void* fn_03268a24(const void*) { return 0; }

extern "C" bool fn_03268a2c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03268a40(void*) {}

extern "C" void* fn_03268a44(const void*, unsigned int) { return 0; }

extern "C" bool fn_03268a4c(void*, const void*) { return true; }

typedef float f32;

extern "C" void fn_0326182c(void*);

namespace {
struct Target {
    char unknown_0[0x274];
    f32 x;
    f32 y;
    f32 z;
};
struct VectorMirrorSource {
    Target* target;
    char unknown_4[0x8C];
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_03268cf0(void* object) {
    VectorMirrorSource* self;
    Target* target;

    self = static_cast<VectorMirrorSource*>(object);
    fn_0326182c(object);
    target = self->target;
    target->x = (f32)self->x;
    target->y = (f32)self->y;
    target->z = (f32)self->z;
}

extern "C" unsigned data_1054c948;

extern "C" float data_1054c94c;

extern "C" float data_1054c950;

extern "C" unsigned data_1054c954;

extern "C" const float data_1029abc8;

extern "C" const float data_1029abcc;

extern "C" void fn_03268e94() {
    data_1054c948 = 0;
    data_1054c94c = data_1029abc8;
    data_1054c950 = data_1029abcc;
    data_1054c954 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fd40, data_1049291c, data_1029ab94, Pointer,
                            data_104879f8, data_104879fc, data_1029ab84, Pointer, data_10485ed4,
                            data_10486d3c, data_1029ab64, Pointer, data_10485ed0, data_10486d38,
                            data_1029ab54);

extern "C" bool fn_03268ed4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
