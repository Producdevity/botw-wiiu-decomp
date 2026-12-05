#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022b8580(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022ba404(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_022ba448(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ba454(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ba460(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ba46c(void* p) { return false; }

extern "C" bool fn_022ba474(void* p) { return false; }

extern "C" bool fn_022ba47c(void* p) { return true; }

extern "C" bool fn_022ba484(void* p) { return true; }

extern "C" bool fn_022ba48c(void* p) { return false; }

extern "C" bool fn_022ba494(void* p) { return false; }

extern "C" bool fn_022ba49c(void* p) { return true; }

extern "C" void* fn_022ba4a8(void*, void*) { return 0; }

extern "C" int fn_022ba4b0(const void*) { return 0; }

extern "C" bool fn_022ba4b8(void* p) { return true; }

extern "C" void* fn_022ba4c0(const void*) { return 0; }

extern "C" bool fn_022ba4c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ba4dc(void*) {}

extern "C" void* fn_022ba4e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ba828(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104897cc, data_104897d0, data_10073868, Token,
                            data_10485ed4, data_10486d3c, data_10073858, Token, data_10485ed0,
                            data_10486d38, data_10073848);

extern "C" bool fn_022ba830(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
