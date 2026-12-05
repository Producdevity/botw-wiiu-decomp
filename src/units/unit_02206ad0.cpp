#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02206b84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02206b90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02206b9c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02206ba8(void* p) { return false; }

extern "C" bool fn_02206bb0(void* p) { return true; }

extern "C" bool fn_02206bb8(void* p) { return false; }

extern "C" bool fn_02206bc0(void* p) { return false; }

extern "C" void* fn_02206bcc(void*, void*) { return 0; }

extern "C" int fn_02206bd4(const void*) { return 0; }

extern "C" bool fn_02206bdc(void* p) { return true; }

extern "C" void* fn_02206be4(const void*) { return 0; }

extern "C" bool fn_02206bec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02206c00(void*) {}

extern "C" void* fn_02206c04(const void*, unsigned int) { return 0; }

extern "C" bool fn_02206c0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488ad8, data_10488adc, data_10052c28, Token,
                            data_10485ed4, data_10486d3c, data_10052c18, Token, data_10485ed0,
                            data_10486d38, data_10052c08);

extern "C" bool fn_02206c98(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_02206d7c(void* p) { return true; }
