#include "botw/ranged_handle.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

struct Opaque_02366b18_40 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02366b18 {
    unsigned char unknown_0[4];
    unsigned char base_4[4];
    unsigned char unknown_8[40];
    unsigned char handle_30[4];
    unsigned char unknown_34[12];
    Opaque_02366b18_40 member_40;
};

extern "C" void fn_02366b18(Opaque_02366b18* self, unsigned flags) {
    if (self) {
        if (&self->member_40) {
            self->member_40.release();
        }
        fn_0378da14(self->handle_30);
        fn_030eb73c(self->base_4, 2);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02366bb8(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_02345624(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10090550;

extern "C" s32 data_10090554;

extern "C" void fn_02366bc0(void* object, void* value) {
    fn_02345624(object, value);
    fn_037946f0(object, (s32)&data_10090554, 0, 0, 0, data_10090550);
}

extern "C" void fn_02366f60(void* object);

extern "C" void fn_023fec98(void* object);

extern "C" void fn_02367080(void* object) {
    __schedule_barrier();
    fn_02366f60(object);
    fn_023fec98(object);
}

extern "C" bool fn_023675b8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_023675fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02367608(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02367614(void* p) { return false; }

extern "C" bool fn_0236761c(void* p) { return false; }

extern "C" bool fn_02367624(void* p) { return true; }

extern "C" bool fn_0236762c(void* p) { return false; }

extern "C" bool fn_02367634(void* p) { return true; }

extern "C" void* fn_02367640(void*, void*) { return 0; }

extern "C" int fn_02367648(const void*) { return 0; }

extern "C" bool fn_02367650(void* p) { return true; }

extern "C" void* fn_02367658(const void*) { return 0; }

extern "C" bool fn_02367660(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02367674(void*) {}

extern "C" void* fn_02367678(const void*, unsigned int) { return 0; }

extern "C" bool fn_02367810(void*, const void*) { return true; }
