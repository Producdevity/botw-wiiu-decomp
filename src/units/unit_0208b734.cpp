#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0208a09c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_0208abc4(int value, void* object) { return (*(int*)((char*)object + 24)) & 1; }

extern "C" bool fn_0208b9a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0208b9b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0208b9c0(void* p) { return false; }

extern "C" bool fn_0208b9c8(void* p) { return false; }

extern "C" bool fn_0208b9d0(void* p) { return true; }

extern "C" bool fn_0208b9d8(void* p) { return false; }

extern "C" bool fn_0208b9e0(void* p) { return false; }

extern "C" bool fn_0208b9e8(void* p) { return true; }

extern "C" void* fn_0208b9f4(void*, void*) { return 0; }

extern "C" int fn_0208b9fc(const void*) { return 0; }

extern "C" bool fn_0208ba04(void* p) { return true; }

extern "C" void* fn_0208ba0c(const void*) { return 0; }

extern "C" bool fn_0208ba14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0208ba28(void*) {}

extern "C" void* fn_0208ba2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0208ba34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104870f4, data_104870f0, data_10010d2c, Token,
                            data_10485ed4, data_10486d3c, data_10010d0c, Token, data_10485ed0,
                            data_10486d38, data_10010cfc);

extern "C" bool fn_0208ba3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
