#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef float f32;

namespace {
struct OwnerTimeState {
    void* owner;
    char unknown_4[0x14];
    f32* time;
    char unknown_1c[0x88 - 0x1C];
    char state[1];
};
} // namespace

extern "C" void fn_02b744a0(void*, float);

extern "C" void fn_03793fcc(void*);

extern "C" void fn_037940ec(void*, float);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_0216701c(void* object) {
    fn_037940ec(static_cast<OwnerTimeState*>(object)->state,
                *static_cast<OwnerTimeState*>(object)->time);
    fn_03793fcc(static_cast<OwnerTimeState*>(object)->state);
    void* target = fn_037966a8(static_cast<OwnerTimeState*>(object)->owner);
    if (target != 0) {
        fn_02b744a0(target, *static_cast<OwnerTimeState*>(object)->time);
    }
}

extern "C" int fn_037a4ed8(void*);

namespace {
struct Target {
    unsigned char unknown_0[0x60];
    unsigned short flags_60;
    unsigned char unknown_62[0x46];
    unsigned int flags_a8;
};
} // namespace

extern "C" void fn_02167a4c(void** owner_slot) {
    Target* target = (Target*)fn_037a4ed8(*owner_slot);
    if (target != 0) {
        unsigned int high_flags = target->flags_a8;
        unsigned int low_flags = target->flags_60;
        low_flags &= 0xFFFFFFCF;
        high_flags &= 0xFFFFFFBF;
        target->flags_60 = low_flags;
        target->flags_a8 = high_flags;
    }
}

extern "C" bool fn_02167dc4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02167e08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02167e14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02167e20(void* p) { return false; }

extern "C" bool fn_02167e28(void* p) { return false; }

extern "C" bool fn_02167e30(void* p) { return true; }

extern "C" bool fn_02167e38(void* p) { return true; }

extern "C" bool fn_02167e40(void* p) { return false; }

extern "C" bool fn_02167e48(void* p) { return false; }

extern "C" bool fn_02167e50(void* p) { return true; }

extern "C" void* fn_02167e5c(void*, void*) { return 0; }

extern "C" int fn_02167e64(const void*) { return 0; }

extern "C" bool fn_02167e6c(void* p) { return true; }

extern "C" void* fn_02167e74(const void*) { return 0; }

extern "C" bool fn_02167e7c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02167e90(void*) {}

extern "C" void* fn_02167e94(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216802c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487f80, data_10487f7c, data_10033788, Pointer,
                            data_10487130, data_10487158, data_10033750, Pointer, data_10485ed4,
                            data_10486d3c, data_10033740, Pointer, data_10485ed0, data_10486d38,
                            data_10033730);

extern "C" bool fn_02168034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
