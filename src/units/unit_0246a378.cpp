#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024698d8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0246992c(void* p) { return true; }

extern "C" bool fn_0246a3ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246a3f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246a404(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246a410(void* p) { return false; }

extern "C" bool fn_0246a418(void* p) { return false; }

extern "C" bool fn_0246a420(void* p) { return true; }

extern "C" bool fn_0246a428(void* p) { return false; }

extern "C" bool fn_0246a430(void* p) { return false; }

extern "C" bool fn_0246a438(void* p) { return true; }

extern "C" void* fn_0246a444(void*, void*) { return 0; }

extern "C" int fn_0246a44c(const void*) { return 0; }

extern "C" bool fn_0246a454(void* p) { return true; }

extern "C" void* fn_0246a45c(const void*) { return 0; }

extern "C" bool fn_0246a464(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246a478(void*) {}

extern "C" void* fn_0246a47c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246a484(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b02c, data_1048b028, data_100bd6d0, Token,
                            data_10485ed4, data_10486d3c, data_100bd6c0, Token, data_10485ed0,
                            data_10486d38, data_100bd6b0);

extern "C" bool fn_0246a48c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
