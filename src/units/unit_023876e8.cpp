#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023871f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0238724c(void* p) { return true; }

extern "C" bool fn_02387910(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02387954(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02387998(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023879a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023879b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023879bc(void* p) { return false; }

extern "C" bool fn_023879c4(void* p) { return false; }

extern "C" bool fn_023879cc(void* p) { return true; }

extern "C" bool fn_023879d4(void* p) { return false; }

extern "C" bool fn_023879dc(void* p) { return false; }

extern "C" bool fn_023879e4(void* p) { return true; }

extern "C" void* fn_023879f0(void*, void*) { return 0; }

extern "C" int fn_023879f8(const void*) { return 0; }

extern "C" bool fn_02387a00(void* p) { return true; }

extern "C" void* fn_02387a08(const void*) { return 0; }

extern "C" bool fn_02387a10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02387a24(void*) {}

extern "C" void* fn_02387a28(const void*, unsigned int) { return 0; }

extern "C" bool fn_02387f00(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a310, data_1048a314, data_10095784, Token,
                            data_10485ed4, data_10486d3c, data_10095774, Token, data_10485ed0,
                            data_10486d38, data_10095764);

extern "C" bool fn_02387f08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
