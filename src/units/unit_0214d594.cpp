#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0214d5e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214d5f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214d600(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214d60c(void* p) { return false; }

extern "C" bool fn_0214d614(void* p) { return false; }

extern "C" bool fn_0214d61c(void* p) { return true; }

extern "C" bool fn_0214d624(void* p) { return false; }

extern "C" bool fn_0214d62c(void* p) { return false; }

extern "C" bool fn_0214d634(void* p) { return true; }

extern "C" void* fn_0214d640(void*, void*) { return 0; }

extern "C" int fn_0214d648(const void*) { return 0; }

extern "C" bool fn_0214d650(void* p) { return true; }

extern "C" void* fn_0214d658(const void*) { return 0; }

extern "C" bool fn_0214d660(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214d674(void*) {}

extern "C" void* fn_0214d678(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214d680(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d60, data_10487d64, data_1002e03c, Token,
                            data_10485ed4, data_10486d3c, data_1002e01c, Token, data_10485ed0,
                            data_10486d38, data_1002e00c);

extern "C" bool fn_0214d688(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
