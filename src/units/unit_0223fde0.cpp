#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0223f090(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0223f0e4(void* p) { return true; }

extern "C" bool fn_02240108(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0224014c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02240158(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02240164(void* p) { return false; }

extern "C" bool fn_0224016c(void* p) { return false; }

extern "C" bool fn_02240174(void* p) { return true; }

extern "C" bool fn_0224017c(void* p) { return false; }

extern "C" bool fn_02240184(void* p) { return false; }

extern "C" bool fn_0224018c(void* p) { return true; }

extern "C" void* fn_02240198(void*, void*) { return 0; }

extern "C" int fn_022401a0(const void*) { return 0; }

extern "C" bool fn_022401a8(void* p) { return true; }

extern "C" void* fn_022401b0(const void*) { return 0; }

extern "C" bool fn_022401b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022401cc(void*) {}

extern "C" void* fn_022401d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02240368(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488f94, data_10488f90, data_1005f794, Token,
                            data_10485ed4, data_10486d3c, data_1005f784, Token, data_10485ed0,
                            data_10486d38, data_1005f774);

extern "C" bool fn_02240370(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
