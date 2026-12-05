#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022f4660(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022f4708(void* p) { return true; }

extern "C" bool fn_022f4c9c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_022f4ce0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f4cec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f4cf8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f4d04(void* p) { return false; }

extern "C" bool fn_022f4d0c(void* p) { return false; }

extern "C" bool fn_022f4d1c(void* p) { return false; }

extern "C" bool fn_022f4d24(void* p) { return false; }

extern "C" bool fn_022f4d2c(void* p) { return true; }

extern "C" void* fn_022f4d38(void*, void*) { return 0; }

extern "C" int fn_022f4d40(const void*) { return 0; }

extern "C" bool fn_022f4d48(void* p) { return true; }

extern "C" void* fn_022f4d50(const void*) { return 0; }

extern "C" bool fn_022f4d58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f4d6c(void*) {}

extern "C" void* fn_022f4d70(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f4f0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489a48, data_10489a4c, data_1007be38, Token,
                            data_10485ed4, data_10486d3c, data_1007be28, Token, data_10485ed0,
                            data_10486d38, data_1007be18);

extern "C" bool fn_022f4f14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
