#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0214a0c0(void* p) { return true; }

extern "C" bool fn_0214ab98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214aba4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214abb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214abbc(void* p) { return false; }

extern "C" bool fn_0214abc4(void* p) { return false; }

extern "C" bool fn_0214abcc(void* p) { return true; }

extern "C" bool fn_0214abd4(void* p) { return false; }

extern "C" bool fn_0214abdc(void* p) { return false; }

extern "C" bool fn_0214abe4(void* p) { return true; }

extern "C" void* fn_0214abf0(void*, void*) { return 0; }

extern "C" int fn_0214abf8(const void*) { return 0; }

extern "C" bool fn_0214ac00(void* p) { return true; }

extern "C" void* fn_0214ac08(const void*) { return 0; }

extern "C" bool fn_0214ac10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214ac24(void*) {}

extern "C" void* fn_0214ac28(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214ac30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d20, data_10487d24, data_1002d660, Token,
                            data_10485ed4, data_10486d3c, data_1002d650, Token, data_10485ed0,
                            data_10486d38, data_1002d640);

extern "C" bool fn_0214ac38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
