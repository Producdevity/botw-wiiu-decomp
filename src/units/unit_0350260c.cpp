#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0350264c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03502658(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03502664(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03502670(void* p) { return false; }

extern "C" bool fn_03502678(void* p) { return false; }

extern "C" bool fn_03502680(void* p) { return true; }

extern "C" bool fn_03502688(void* p) { return false; }

extern "C" bool fn_03502690(void* p) { return false; }

extern "C" bool fn_03502698(void* p) { return true; }

extern "C" void* fn_035026a4(void*, void*) { return 0; }

extern "C" int fn_035026ac(const void*) { return 0; }

extern "C" bool fn_035026b4(void* p) { return true; }

extern "C" void* fn_035026bc(const void*) { return 0; }

extern "C" bool fn_035026c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_035026d8(void*) {}

extern "C" void* fn_035026dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_03502894(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdb8, data_10494014, data_102d1be0, Token,
                            data_10485ed4, data_10486d3c, data_102d1bd0, Token, data_10485ed0,
                            data_10486d38, data_102d1bc0);

extern "C" bool fn_0350289c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
