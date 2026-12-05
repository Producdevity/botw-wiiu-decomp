#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02be5990(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02be599c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02be59a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02be59b4(void* p) { return false; }

extern "C" bool fn_02be59bc(void* p) { return false; }

extern "C" bool fn_02be59c4(void* p) { return true; }

extern "C" bool fn_02be59cc(void* p) { return false; }

extern "C" bool fn_02be59d4(void* p) { return false; }

extern "C" bool fn_02be59dc(void* p) { return true; }

extern "C" void* fn_02be59e8(void*, void*) { return 0; }

extern "C" int fn_02be59f0(const void*) { return 0; }

extern "C" bool fn_02be59f8(void* p) { return true; }

extern "C" void* fn_02be5a00(const void*) { return 0; }

extern "C" bool fn_02be5a08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02be5a1c(void*) {}

extern "C" void* fn_02be5a20(const void*, unsigned int) { return 0; }

extern "C" bool fn_02be5a28(void*, const void*) { return true; }

extern "C" bool fn_02be5a30(void* p) { return true; }

extern "C" bool fn_02be5a38(void* p) { return false; }

extern "C" bool fn_02be5a40(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fcb8, data_10490618, data_101bb828, Pointer,
                            data_1048fbdc, data_10490534, data_101bb818, Pointer, data_10485ed4,
                            data_10486d3c, data_101bb7f8, Pointer, data_10485ed0, data_10486d38,
                            data_101bb7e8);

extern "C" bool fn_02be5a48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
