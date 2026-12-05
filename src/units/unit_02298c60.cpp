#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022988a4(void* p) { return false; }

extern "C" bool fn_022988ac(void* p) { return false; }

extern "C" unsigned fn_022988b4(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" void fn_02296800(void* object, unsigned flags);

extern "C" void fn_0229897c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02296800, 0, 0>(object, release_flags);
}

extern "C" void fn_0229685c(void* context);

extern "C" void fn_02296adc(void* context);

extern "C" void fn_02298a80(void* context) {
    __schedule_barrier();
    fn_0229685c(context);
    fn_02296adc(context);
}

extern "C" unsigned data_104b29c8;

extern "C" float data_104b29cc;

extern "C" float data_104b29d0;

extern "C" unsigned data_104b29d4;

extern "C" const float data_1006e420;

extern "C" const float data_1006e424;

extern "C" void fn_02298c60() {
    data_104b29c8 = 0;
    data_104b29cc = data_1006e420;
    data_104b29d0 = data_1006e424;
    data_104b29d4 = 0x8004efu;
}

extern "C" bool fn_02298ca0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02298ce4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02298cf0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02298cfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02298d08(void* p) { return false; }

extern "C" bool fn_02298d10(void* p) { return false; }

extern "C" bool fn_02298d18(void* p) { return true; }

extern "C" bool fn_02298d20(void* p) { return false; }

extern "C" bool fn_02298d28(void* p) { return false; }

extern "C" bool fn_02298d30(void* p) { return true; }

extern "C" void* fn_02298d3c(void*, void*) { return 0; }

extern "C" int fn_02298d44(const void*) { return 0; }

extern "C" bool fn_02298d4c(void* p) { return true; }

extern "C" void* fn_02298d54(const void*) { return 0; }

extern "C" bool fn_02298d5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02298d70(void*) {}

extern "C" void* fn_02298d74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02298f0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104894e8, data_104894ec, data_1006e3f0, Pointer,
                            data_104894e0, data_104894e4, data_1006e3e0, Pointer, data_10485ed4,
                            data_10486d3c, data_1006e3d0, Pointer, data_10485ed0, data_10486d38,
                            data_1006e3c0);

extern "C" bool fn_02298f14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
