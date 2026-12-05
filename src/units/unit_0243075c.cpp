#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_037966a8(void* object);

extern "C" void* fn_0243022c(void* object) { return fn_037966a8(*(char**)object); }

extern "C" bool fn_024307c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024307d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024307e0(void* p) { return false; }

extern "C" bool fn_024307e8(void* p) { return false; }

extern "C" bool fn_024307f0(void* p) { return true; }

extern "C" bool fn_024307f8(void* p) { return true; }

extern "C" bool fn_02430800(void* p) { return false; }

extern "C" bool fn_02430808(void* p) { return true; }

extern "C" void* fn_02430814(void*, void*) { return 0; }

extern "C" int fn_0243081c(const void*) { return 0; }

extern "C" bool fn_02430824(void* p) { return true; }

extern "C" void* fn_0243082c(const void*) { return 0; }

extern "C" bool fn_02430834(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02430848(void*) {}

extern "C" void* fn_0243084c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02430854(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ad34, data_1048ad38, data_100b3be0, Token,
                            data_10485ed4, data_10486d3c, data_100b3b98, Token, data_10485ed0,
                            data_10486d38, data_100b3b88);

extern "C" bool fn_0243085c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
