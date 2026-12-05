#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020738c0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02073aa4(void*) { return true; }

extern "C" bool fn_0207453c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02074580(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207458c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02074598(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020745a4(void*) { return false; }

extern "C" bool fn_020745ac(void*) { return false; }

extern "C" bool fn_020745bc(void*) { return false; }

extern "C" bool fn_020745c4(void*) { return false; }

extern "C" bool fn_020745cc(void*) { return true; }

extern "C" void* fn_020745d8(void*, void*) { return 0; }

extern "C" int fn_020745e0(const void*) { return 0; }

extern "C" bool fn_020745e8(void*) { return true; }

extern "C" void* fn_020745f0(const void*) { return 0; }

extern "C" bool fn_020745f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207460c(void*) {}

extern "C" void* fn_02074610(const void*, unsigned int) { return 0; }

extern "C" bool fn_020747ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e78, data_10486e7c, data_1000c580, Token,
                            data_10485ed4, data_10486d3c, data_1000c570, Token, data_10485ed0,
                            data_10486d38, data_1000c560);

extern "C" bool fn_020747b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
