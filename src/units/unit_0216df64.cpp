#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0216e330(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0216e374(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216e380(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216e38c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216e398(void* p) { return false; }

extern "C" bool fn_0216e3a0(void* p) { return false; }

extern "C" bool fn_0216e3a8(void* p) { return true; }

extern "C" bool fn_0216e3b0(void* p) { return false; }

extern "C" bool fn_0216e3b8(void* p) { return false; }

extern "C" bool fn_0216e3c0(void* p) { return true; }

extern "C" void* fn_0216e3cc(void*, void*) { return 0; }

extern "C" int fn_0216e3d4(const void*) { return 0; }

extern "C" bool fn_0216e3dc(void* p) { return true; }

extern "C" void* fn_0216e3e4(const void*) { return 0; }

extern "C" bool fn_0216e3ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216e400(void*) {}

extern "C" void* fn_0216e404(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216e59c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487fc8, data_10487fc4, data_10034510, Token,
                            data_10485ed4, data_10486d3c, data_10034500, Token, data_10485ed0,
                            data_10486d38, data_100344f0);

extern "C" bool fn_0216e5a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
