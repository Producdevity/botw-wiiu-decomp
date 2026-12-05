#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02bd537c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bd5388(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bd5394(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bd53a0(void* p) { return false; }

extern "C" bool fn_02bd53a8(void* p) { return false; }

extern "C" bool fn_02bd53b0(void* p) { return true; }

extern "C" bool fn_02bd53b8(void* p) { return false; }

extern "C" bool fn_02bd53c0(void* p) { return false; }

extern "C" bool fn_02bd53c8(void* p) { return true; }

extern "C" void* fn_02bd53d4(void*, void*) { return 0; }

extern "C" int fn_02bd53dc(const void*) { return 0; }

extern "C" bool fn_02bd53e4(void* p) { return true; }

extern "C" void* fn_02bd53ec(const void*) { return 0; }

extern "C" bool fn_02bd53f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bd5408(void*) {}

extern "C" void* fn_02bd540c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bd5414(void*, const void*) { return true; }

extern "C" bool fn_02bd541c(void* p) { return true; }

extern "C" bool fn_02bd5424(void* p) { return false; }

extern "C" bool fn_02bd542c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fc88, data_104905ec, data_101ba13c, Pointer,
                            data_1048fbdc, data_10490534, data_101ba12c, Pointer, data_10485ed4,
                            data_10486d3c, data_101ba10c, Pointer, data_10485ed0, data_10486d38,
                            data_101ba0fc);

extern "C" bool fn_02bd5434(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
