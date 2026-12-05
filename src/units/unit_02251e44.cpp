#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0225206c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02252078(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02252084(void* p) { return false; }

extern "C" bool fn_0225208c(void* p) { return false; }

extern "C" bool fn_02252094(void* p) { return true; }

extern "C" bool fn_0225209c(void* p) { return false; }

extern "C" bool fn_022520a4(void* p) { return false; }

extern "C" bool fn_022520ac(void* p) { return true; }

extern "C" void* fn_022520b8(void*, void*) { return 0; }

extern "C" int fn_022520c0(const void*) { return 0; }

extern "C" bool fn_022520c8(void* p) { return true; }

extern "C" void* fn_022520d0(const void*) { return 0; }

extern "C" bool fn_022520d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022520ec(void*) {}

extern "C" void* fn_022520f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022520f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048902c, data_10489030, data_10061dfc, Pointer,
                            data_10489024, data_10489028, data_10061dec, Pointer, data_10485ed4,
                            data_10486d3c, data_10061db4, Pointer, data_10485ed0, data_10486d38,
                            data_10061da4);

extern "C" bool fn_02252100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
