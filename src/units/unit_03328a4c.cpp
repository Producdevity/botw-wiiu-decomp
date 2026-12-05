#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_1054df94;

extern "C" float data_1054df98;

extern "C" float data_1054df9c;

extern "C" unsigned data_1054dfa0;

extern "C" const float data_102b124c;

extern "C" const float data_102b1250;

extern "C" void fn_03328a4c() {
    data_1054df94 = 0;
    data_1054df98 = data_102b124c;
    data_1054df9c = data_102b1250;
    data_1054dfa0 = 0x8004efu;
}

extern "C" bool fn_03328a8c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_03328ad0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03328adc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03328ae8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03328af4(void* p) { return false; }

extern "C" bool fn_03328afc(void* p) { return false; }

extern "C" bool fn_03328b04(void* p) { return true; }

extern "C" bool fn_03328b0c(void* p) { return true; }

extern "C" bool fn_03328b14(void* p) { return false; }

extern "C" bool fn_03328b1c(void* p) { return false; }

extern "C" bool fn_03328b24(void* p) { return true; }

extern "C" void* fn_03328b30(void*, void*) { return 0; }

extern "C" int fn_03328b38(const void*) { return 0; }

extern "C" bool fn_03328b40(void* p) { return true; }

extern "C" void* fn_03328b48(const void*) { return 0; }

extern "C" bool fn_03328b50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03328b64(void*) {}

extern "C" void* fn_03328b68(const void*, unsigned int) { return 0; }

extern "C" bool fn_03328d00(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe2c, data_10492e40, data_102b11e0, Token,
                            data_10485ed4, data_10486d3c, data_102b11d0, Token, data_10485ed0,
                            data_10486d38, data_102b11c0);

extern "C" bool fn_03328d08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
