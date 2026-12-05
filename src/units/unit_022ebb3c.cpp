#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022e9c10(void* p) { return true; }

extern "C" bool fn_022ebb90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022ebbd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ebbe0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ebbec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ebbf8(void* p) { return false; }

extern "C" bool fn_022ebc00(void* p) { return false; }

extern "C" bool fn_022ebc08(void* p) { return true; }

extern "C" bool fn_022ebc10(void* p) { return false; }

extern "C" bool fn_022ebc18(void* p) { return false; }

extern "C" bool fn_022ebc20(void* p) { return true; }

extern "C" void* fn_022ebc2c(void*, void*) { return 0; }

extern "C" int fn_022ebc34(const void*) { return 0; }

extern "C" bool fn_022ebc3c(void* p) { return true; }

extern "C" void* fn_022ebc44(const void*) { return 0; }

extern "C" bool fn_022ebc4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ebc60(void*) {}

extern "C" void* fn_022ebc64(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ebdfc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104899e0, data_104899dc, data_1007a958, Token,
                            data_10485ed4, data_10486d3c, data_1007a948, Token, data_10485ed0,
                            data_10486d38, data_1007a938);

extern "C" bool fn_022ebe04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
