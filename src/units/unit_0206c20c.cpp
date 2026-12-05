#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0206bd24(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0206bd78(void*) { return true; }

extern "C" bool fn_0206c260(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0206c2a4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0206c2e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206c2f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206c300(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206c30c(void*) { return false; }

extern "C" bool fn_0206c314(void*) { return false; }

extern "C" bool fn_0206c31c(void*) { return true; }

extern "C" bool fn_0206c324(void*) { return false; }

extern "C" bool fn_0206c32c(void*) { return false; }

extern "C" bool fn_0206c334(void*) { return true; }

extern "C" void* fn_0206c340(void*, void*) { return 0; }

extern "C" int fn_0206c348(const void*) { return 0; }

extern "C" bool fn_0206c350(void*) { return true; }

extern "C" void* fn_0206c358(const void*) { return 0; }

extern "C" bool fn_0206c360(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206c374(void*) {}

extern "C" void* fn_0206c378(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206c6a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d98, data_10486d9c, data_1000b2ec, Token,
                            data_10485ed4, data_10486d3c, data_1000b2dc, Token, data_10485ed0,
                            data_10486d38, data_1000b2cc);

extern "C" bool fn_0206c6a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
