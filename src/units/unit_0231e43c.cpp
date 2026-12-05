#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231e33c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231e664(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231e670(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231e67c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231e688(void* p) { return false; }

extern "C" bool fn_0231e690(void* p) { return false; }

extern "C" bool fn_0231e698(void* p) { return true; }

extern "C" bool fn_0231e6a4(void* p) { return false; }

extern "C" bool fn_0231e6ac(void* p) { return false; }

extern "C" bool fn_0231e6b4(void* p) { return true; }

extern "C" void* fn_0231e6c0(void*, void*) { return 0; }

extern "C" int fn_0231e6c8(const void*) { return 0; }

extern "C" bool fn_0231e6d0(void* p) { return true; }

extern "C" void* fn_0231e6d8(const void*) { return 0; }

extern "C" bool fn_0231e6e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231e6f4(void*) {}

extern "C" void* fn_0231e6f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231e700(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489dd0, data_10489dd4, data_10085404, Token,
                            data_10485ed4, data_10486d3c, data_100853e4, Token, data_10485ed0,
                            data_10486d38, data_100853d4);

extern "C" bool fn_0231e708(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
