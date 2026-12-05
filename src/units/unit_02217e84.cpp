#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0221776c(void* p) { return true; }

extern "C" void fn_022177ac() {}

extern "C" void fn_022177b0(void* object) {}

extern "C" bool fn_02217f38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02217f44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02217f50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02217f5c(void* p) { return false; }

extern "C" bool fn_02217f64(void* p) { return false; }

extern "C" bool fn_02217f6c(void* p) { return true; }

extern "C" bool fn_02217f74(void* p) { return false; }

extern "C" bool fn_02217f7c(void* p) { return false; }

extern "C" bool fn_02217f84(void* p) { return true; }

extern "C" void* fn_02217f90(void*, void*) { return 0; }

extern "C" int fn_02217f98(const void*) { return 0; }

extern "C" bool fn_02217fa0(void* p) { return true; }

extern "C" void* fn_02217fa8(const void*) { return 0; }

extern "C" bool fn_02217fb0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02217fc4(void*) {}

extern "C" void* fn_02217fc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02217fd0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104889c8, data_104889cc, data_10057198, Pointer,
                            data_10488978, data_1048897c, data_10057188, Pointer, data_10485ed4,
                            data_10486d3c, data_10057178, Pointer, data_10485ed0, data_10486d38,
                            data_10057168);

extern "C" bool fn_02217fd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
