#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_034fe854(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_034ff534(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_034ff540(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_034ff54c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_034ff558(void* p) { return false; }

extern "C" bool fn_034ff560(void* p) { return false; }

extern "C" bool fn_034ff568(void* p) { return true; }

extern "C" bool fn_034ff570(void* p) { return false; }

extern "C" bool fn_034ff578(void* p) { return false; }

extern "C" bool fn_034ff580(void* p) { return true; }

extern "C" void* fn_034ff58c(void*, void*) { return 0; }

extern "C" int fn_034ff594(const void*) { return 0; }

extern "C" bool fn_034ff59c(void* p) { return true; }

extern "C" void* fn_034ff5a4(const void*) { return 0; }

extern "C" bool fn_034ff5ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_034ff5c0(void*) {}

extern "C" void* fn_034ff5c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_034ff5cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd34, data_10493fe8, data_102d1250, Token,
                            data_10485ed4, data_10486d3c, data_102d1230, Token, data_10485ed0,
                            data_10486d38, data_102d1220);

extern "C" bool fn_034ff5d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
