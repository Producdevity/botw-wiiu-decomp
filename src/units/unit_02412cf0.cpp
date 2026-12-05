#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0245cc44(void* context);

extern "C" void fn_024127f0(void* context);

extern "C" void fn_02412c1c(void* context) {
    __schedule_barrier();
    fn_0245cc44(context);
    fn_024127f0(context);
}

extern "C" bool fn_02412d44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02412d50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02412d5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02412d68(void* p) { return false; }

extern "C" bool fn_02412d70(void* p) { return false; }

extern "C" bool fn_02412d78(void* p) { return true; }

extern "C" bool fn_02412d80(void* p) { return false; }

extern "C" bool fn_02412d88(void* p) { return false; }

extern "C" bool fn_02412d90(void* p) { return true; }

extern "C" void* fn_02412d9c(void*, void*) { return 0; }

extern "C" int fn_02412da4(const void*) { return 0; }

extern "C" bool fn_02412dac(void* p) { return true; }

extern "C" void* fn_02412db4(const void*) { return 0; }

extern "C" bool fn_02412dbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02412dd0(void*) {}

extern "C" void* fn_02412dd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02412ddc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aad8, data_1048aad4, data_100ad948, Pointer,
                            data_104875b8, data_104875bc, data_100ad938, Pointer, data_10485ed4,
                            data_10486d3c, data_100ad928, Pointer, data_10485ed0, data_10486d38,
                            data_100ad918);

extern "C" bool fn_02412de4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
