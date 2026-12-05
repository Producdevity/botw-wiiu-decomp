#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02266cbc(void* p) { return true; }

extern "C" void fn_023fec98(void* object);

extern "C" void fn_02266eac(void* object) { fn_023fec98(object); }

extern "C" bool fn_02267240(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226724c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02267258(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02267264(void* p) { return false; }

extern "C" bool fn_0226726c(void* p) { return false; }

extern "C" bool fn_02267274(void* p) { return true; }

extern "C" bool fn_0226727c(void* p) { return false; }

extern "C" bool fn_02267284(void* p) { return false; }

extern "C" bool fn_0226728c(void* p) { return true; }

extern "C" void* fn_02267298(void*, void*) { return 0; }

extern "C" int fn_022672a0(const void*) { return 0; }

extern "C" bool fn_022672a8(void* p) { return true; }

extern "C" void* fn_022672b0(const void*) { return 0; }

extern "C" bool fn_022672b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022672cc(void*) {}

extern "C" void* fn_022672d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022672d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104891ec, data_104891f0, data_10066558, Pointer,
                            data_10487388, data_10487384, data_10066548, Pointer, data_10487130,
                            data_10487158, data_10066538, Token, data_10485ed4, data_10486d3c,
                            data_10066528, Token, data_10485ed0, data_10486d38, data_10066518);

extern "C" bool fn_022672e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
