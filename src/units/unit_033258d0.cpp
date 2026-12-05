#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03324c7c(void* p) { return false; }

extern "C" bool fn_03324c84(void* p) { return false; }

extern "C" bool fn_03324c94(void* p) { return false; }

extern "C" bool fn_03324c9c(void* p) { return false; }

extern "C" unsigned data_1054df54;

extern "C" float data_1054df58;

extern "C" float data_1054df5c;

extern "C" unsigned data_1054df60;

extern "C" const float data_102b0bb8;

extern "C" const float data_102b0bbc;

extern "C" void fn_033258d0() {
    data_1054df54 = 0;
    data_1054df58 = data_102b0bb8;
    data_1054df5c = data_102b0bbc;
    data_1054df60 = 0x8004efu;
}

extern "C" bool fn_03325910(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_03325954(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03325960(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0332596c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03325978(void* p) { return false; }

extern "C" bool fn_03325980(void* p) { return false; }

extern "C" bool fn_03325988(void* p) { return true; }

extern "C" bool fn_03325990(void* p) { return true; }

extern "C" bool fn_03325998(void* p) { return false; }

extern "C" bool fn_033259a0(void* p) { return false; }

extern "C" bool fn_033259a8(void* p) { return true; }

extern "C" void* fn_033259b4(void*, void*) { return 0; }

extern "C" int fn_033259bc(const void*) { return 0; }

extern "C" bool fn_033259c4(void* p) { return true; }

extern "C" void* fn_033259cc(const void*) { return 0; }

extern "C" bool fn_033259d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_033259e8(void*) {}

extern "C" void* fn_033259ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_03325b84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d50, data_10489d54, data_102b0b48, Token,
                            data_10485ed4, data_10486d3c, data_102b0b38, Token, data_10485ed0,
                            data_10486d38, data_102b0b28);

extern "C" bool fn_03325b8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
