#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02418810(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241881c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02418828(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02418834(void* p) { return false; }

extern "C" bool fn_0241883c(void* p) { return false; }

extern "C" bool fn_02418844(void* p) { return true; }

extern "C" bool fn_0241884c(void* p) { return false; }

extern "C" bool fn_02418854(void* p) { return false; }

extern "C" bool fn_0241885c(void* p) { return true; }

extern "C" void* fn_02418868(void*, void*) { return 0; }

extern "C" int fn_02418870(const void*) { return 0; }

extern "C" bool fn_02418878(void* p) { return true; }

extern "C" void* fn_02418880(const void*) { return 0; }

extern "C" bool fn_02418888(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241889c(void*) {}

extern "C" void* fn_024188a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_024188a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab1c, data_1048ab20, data_100ae6dc, Token,
                            data_10485ed4, data_10486d3c, data_100ae6cc, Token, data_10485ed0,
                            data_10486d38, data_100ae6bc);

extern "C" bool fn_024188b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
