#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e2f50(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023e2fa4(void* p) { return true; }

extern "C" bool fn_023e42f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_023e4338(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023e437c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e4388(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023e4394(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e43a0(void* p) { return false; }

extern "C" bool fn_023e43a8(void* p) { return false; }

extern "C" bool fn_023e43b0(void* p) { return true; }

extern "C" bool fn_023e43b8(void* p) { return false; }

extern "C" bool fn_023e43c0(void* p) { return false; }

extern "C" bool fn_023e43c8(void* p) { return true; }

extern "C" void* fn_023e43d4(void*, void*) { return 0; }

extern "C" int fn_023e43dc(const void*) { return 0; }

extern "C" bool fn_023e43e4(void* p) { return true; }

extern "C" void* fn_023e43ec(const void*) { return 0; }

extern "C" bool fn_023e43f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e4408(void*) {}

extern "C" void* fn_023e440c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e4734(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a80c, data_1048a808, data_100a5ca0, Token,
                            data_10485ed4, data_10486d3c, data_100a5c90, Token, data_10485ed0,
                            data_10486d38, data_100a5c80);

extern "C" bool fn_023e473c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
