#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f8ce8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021f8d3c(void* p) { return true; }

extern "C" bool fn_021f92d0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_021f9314(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f9320(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f932c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f9338(void* p) { return false; }

extern "C" bool fn_021f9340(void* p) { return false; }

extern "C" bool fn_021f9348(void* p) { return true; }

extern "C" bool fn_021f9350(void* p) { return false; }

extern "C" bool fn_021f9358(void* p) { return false; }

extern "C" bool fn_021f9360(void* p) { return true; }

extern "C" void* fn_021f936c(void*, void*) { return 0; }

extern "C" int fn_021f9374(const void*) { return 0; }

extern "C" bool fn_021f937c(void* p) { return true; }

extern "C" void* fn_021f9384(const void*) { return 0; }

extern "C" bool fn_021f938c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f93a0(void*) {}

extern "C" void* fn_021f93a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f953c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104889c0, data_104889c4, data_1004fa94, Token,
                            data_10485ed4, data_10486d3c, data_1004fa84, Token, data_10485ed0,
                            data_10486d38, data_1004fa74);

extern "C" bool fn_021f9544(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
