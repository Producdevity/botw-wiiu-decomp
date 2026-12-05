#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02392eac(void* p) { return true; }

extern "C" bool fn_02393ce0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02393cec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02393cf8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02393d04(void* p) { return false; }

extern "C" bool fn_02393d0c(void* p) { return false; }

extern "C" bool fn_02393d14(void* p) { return true; }

extern "C" bool fn_02393d1c(void* p) { return false; }

extern "C" bool fn_02393d24(void* p) { return false; }

extern "C" bool fn_02393d2c(void* p) { return true; }

extern "C" void* fn_02393d38(void*, void*) { return 0; }

extern "C" int fn_02393d40(const void*) { return 0; }

extern "C" bool fn_02393d48(void* p) { return true; }

extern "C" void* fn_02393d50(const void*) { return 0; }

extern "C" bool fn_02393d58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02393d6c(void*) {}

extern "C" void* fn_02393d70(const void*, unsigned int) { return 0; }

extern "C" bool fn_02393d78(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a3bc, data_1048a3c0, data_10097654, Token,
                            data_10485ed4, data_10486d3c, data_10097644, Token, data_10485ed0,
                            data_10486d38, data_10097634);

extern "C" bool fn_02393d80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
