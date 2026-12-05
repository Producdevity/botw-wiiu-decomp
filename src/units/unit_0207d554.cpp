#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207c14c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0207d0e8(void*) { return true; }

extern "C" bool fn_0207d5c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207d5d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207d5e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207d5ec(void*) { return false; }

extern "C" bool fn_0207d5f4(void*) { return false; }

extern "C" bool fn_0207d5fc(void* p) { return true; }

extern "C" bool fn_0207d604(void* p) { return false; }

extern "C" bool fn_0207d60c(void* p) { return false; }

extern "C" bool fn_0207d614(void* p) { return true; }

extern "C" void* fn_0207d620(void*, void*) { return 0; }

extern "C" int fn_0207d628(const void*) { return 0; }

extern "C" bool fn_0207d630(void* p) { return true; }

extern "C" void* fn_0207d638(const void*) { return 0; }

extern "C" bool fn_0207d640(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207d654(void*) {}

extern "C" void* fn_0207d658(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207d660(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f9c, data_10486f98, data_1000e184, Token,
                            data_10485ed4, data_10486d3c, data_1000e174, Token, data_10485ed0,
                            data_10486d38, data_1000e164);

extern "C" bool fn_0207d668(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
