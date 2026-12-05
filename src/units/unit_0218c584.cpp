#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0218bee0(void* p) { return true; }

extern "C" void fn_0218bee8(void* p) { *((unsigned char*)p + 36) = 0; }

extern "C" bool fn_0218c7cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218c7d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218c7e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218c7f0(void* p) { return false; }

extern "C" bool fn_0218c7f8(void* p) { return false; }

extern "C" bool fn_0218c800(void* p) { return true; }

extern "C" bool fn_0218c808(void* p) { return false; }

extern "C" bool fn_0218c810(void* p) { return false; }

extern "C" bool fn_0218c818(void* p) { return true; }

extern "C" void* fn_0218c824(void*, void*) { return 0; }

extern "C" int fn_0218c82c(const void*) { return 0; }

extern "C" bool fn_0218c834(void* p) { return true; }

extern "C" void* fn_0218c83c(const void*) { return 0; }

extern "C" bool fn_0218c844(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0218c858(void*) {}

extern "C" void* fn_0218c85c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218c864(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104881f4, data_104881f8, data_1003a1b4, Token,
                            data_10485ed4, data_10486d3c, data_1003a194, Token, data_10485ed0,
                            data_10486d38, data_1003a184);

extern "C" bool fn_0218c86c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
