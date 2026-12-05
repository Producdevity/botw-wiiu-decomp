#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0350d37c(void* p) { return (char*)p + 96; }

extern "C" bool fn_0350d384(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350d390(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350d39c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0350d3a8(void* p) { return false; }

extern "C" bool fn_0350d3b0(void* p) { return false; }

extern "C" bool fn_0350d3b8(void* p) { return true; }

extern "C" bool fn_0350d3c0(void* p) { return false; }

extern "C" bool fn_0350d3c8(void* p) { return true; }

extern "C" void* fn_0350d3d4(void*, void*) { return 0; }

extern "C" int fn_0350d3dc(const void*) { return 0; }

extern "C" bool fn_0350d3e4(void* p) { return true; }

extern "C" void* fn_0350d3ec(const void*) { return 0; }

extern "C" bool fn_0350d3f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0350d408(void*) {}

extern "C" void* fn_0350d40c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350d414(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10490120, data_104940a4, data_102d38dc, Pointer,
                            data_10486d78, data_10486e2c, data_102d38cc, Pointer, data_10485ed4,
                            data_10486d3c, data_102d38bc, Pointer, data_10485ed0, data_10486d38,
                            data_102d38ac);

extern "C" bool fn_0350d424(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
