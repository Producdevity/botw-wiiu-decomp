#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0311da60(void* p) { return true; }

extern "C" bool fn_0311e424(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311e430(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0311e43c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0311e448(void* p) { return false; }

extern "C" bool fn_0311e450(void* p) { return false; }

extern "C" bool fn_0311e460(void* p) { return false; }

extern "C" bool fn_0311e468(void* p) { return false; }

extern "C" bool fn_0311e470(void* p) { return true; }

extern "C" void* fn_0311e47c(void*, void*) { return 0; }

extern "C" int fn_0311e484(const void*) { return 0; }

extern "C" bool fn_0311e48c(void* p) { return true; }

extern "C" void* fn_0311e494(const void*) { return 0; }

extern "C" bool fn_0311e49c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0311e4b0(void*) {}

extern "C" void* fn_0311e4b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0311e670(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490154, data_10492620, data_10283364, Token,
                            data_10485ed4, data_10486d3c, data_10283354, Token, data_10485ed0,
                            data_10486d38, data_10283344);

extern "C" bool fn_0311e678(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
