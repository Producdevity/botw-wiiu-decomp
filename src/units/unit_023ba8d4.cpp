#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ba32c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_023ba380() { return 1; }

extern "C" bool fn_023ba928(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ba934(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ba940(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ba94c(void* p) { return false; }

extern "C" bool fn_023ba954(void* p) { return false; }

extern "C" bool fn_023ba95c(void* p) { return true; }

extern "C" bool fn_023ba964(void* p) { return false; }

extern "C" bool fn_023ba96c(void* p) { return false; }

extern "C" bool fn_023ba974(void* p) { return true; }

extern "C" void* fn_023ba980(void*, void*) { return 0; }

extern "C" int fn_023ba988(const void*) { return 0; }

extern "C" bool fn_023ba990(void* p) { return true; }

extern "C" void* fn_023ba998(const void*) { return 0; }

extern "C" bool fn_023ba9a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ba9b4(void*) {}

extern "C" void* fn_023ba9b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ba9c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488f70, data_10488f6c, data_1009fa1c, Token,
                            data_10485ed4, data_10486d3c, data_1009fa0c, Token, data_10485ed0,
                            data_10486d38, data_1009f9fc);

extern "C" bool fn_023ba9c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
