#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021733d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0217341c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02173428(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02173434(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02173440(void* p) { return false; }

extern "C" bool fn_02173448(void* p) { return false; }

extern "C" bool fn_02173450(void* p) { return true; }

extern "C" bool fn_02173458(void* p) { return false; }

extern "C" bool fn_02173460(void* p) { return false; }

extern "C" bool fn_02173468(void* p) { return true; }

extern "C" void* fn_02173474(void*, void*) { return 0; }

extern "C" int fn_0217347c(const void*) { return 0; }

extern "C" bool fn_02173484(void* p) { return true; }

extern "C" void* fn_0217348c(const void*) { return 0; }

extern "C" bool fn_02173494(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021734a8(void*) {}

extern "C" void* fn_021734ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_02173644(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486ee4, data_10486ee8, data_10035844, Token,
                            data_10485ed4, data_10486d3c, data_10035834, Token, data_10485ed0,
                            data_10486d38, data_10035824);

extern "C" bool fn_0217364c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
