#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021cd440(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021cd44c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021cd458(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021cd464(void* p) { return false; }

extern "C" bool fn_021cd46c(void* p) { return false; }

extern "C" bool fn_021cd474(void* p) { return true; }

extern "C" bool fn_021cd47c(void* p) { return false; }

extern "C" bool fn_021cd484(void* p) { return false; }

extern "C" bool fn_021cd48c(void* p) { return true; }

extern "C" void* fn_021cd498(void*, void*) { return 0; }

extern "C" int fn_021cd4a0(const void*) { return 0; }

extern "C" bool fn_021cd4a8(void* p) { return true; }

extern "C" void* fn_021cd4b0(const void*) { return 0; }

extern "C" bool fn_021cd4b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021cd4cc(void*) {}

extern "C" void* fn_021cd4d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021cd4d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104880c0, data_104880c4, data_10045450, Token,
                            data_10485ed4, data_10486d3c, data_10045440, Token, data_10485ed0,
                            data_10486d38, data_10045430);

extern "C" bool fn_021cd4e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
