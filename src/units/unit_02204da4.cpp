#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022316e4(void* object, unsigned flags);

extern "C" void fn_022047f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022316e4, 0, 0>(object, release_flags);
}

typedef unsigned char u8;

typedef int s32;

typedef float f32;

extern "C" void fn_0223174c(void*);

extern "C" float fn_03c6fcf0(const float*);

namespace {
struct BaseScaleOwner {
    s32 base;
    char unknown_4[7];
    u8 flags;
    char unknown_c[0x28];
    f32 scale_x;
    f32 scale_y;
};
} // namespace

extern "C" void fn_02204850(void* object) {
    BaseScaleOwner* self = static_cast<BaseScaleOwner*>(object);
    f32 scale;

    fn_0223174c(self);
    scale = fn_03c6fcf0((const float*)(self->base + 0x25C));
    self->scale_x = scale;
    self->scale_y = scale;
    self->flags |= 4;
}

extern "C" bool fn_02204e18(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02204e5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02204e68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02204e74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02204e80(void* p) { return false; }

extern "C" bool fn_02204e88(void* p) { return false; }

extern "C" bool fn_02204e90(void* p) { return true; }

extern "C" bool fn_02204e98(void* p) { return false; }

extern "C" bool fn_02204ea0(void* p) { return false; }

extern "C" bool fn_02204ea8(void* p) { return true; }

extern "C" void* fn_02204eb4(void*, void*) { return 0; }

extern "C" int fn_02204ebc(const void*) { return 0; }

extern "C" bool fn_02204ec4(void* p) { return true; }

extern "C" void* fn_02204ecc(const void*) { return 0; }

extern "C" bool fn_02204ed4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02204ee8(void*) {}

extern "C" void* fn_02204eec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02205084(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488ab8, data_10488ab4, data_10052604, Pointer,
                            data_10487920, data_1048791c, data_100525f4, Pointer, data_10485ed4,
                            data_10486d3c, data_100525e4, Pointer, data_10485ed0, data_10486d38,
                            data_100525d4);

extern "C" bool fn_0220508c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
