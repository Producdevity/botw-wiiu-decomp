#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0217dfa0(void* object, unsigned flags);

extern "C" void fn_0217b6b0(void* object, unsigned flags) {
    teardown::destroy<fn_0217dfa0, 0, 0>(object, flags);
}

extern "C" bool fn_0217b8f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217b900(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217b90c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217b918(void* p) { return false; }

extern "C" bool fn_0217b920(void* p) { return false; }

extern "C" bool fn_0217b928(void* p) { return true; }

extern "C" bool fn_0217b930(void* p) { return false; }

extern "C" bool fn_0217b938(void* p) { return false; }

extern "C" bool fn_0217b940(void* p) { return true; }

extern "C" void* fn_0217b94c(void*, void*) { return 0; }

extern "C" int fn_0217b954(const void*) { return 0; }

extern "C" bool fn_0217b95c(void* p) { return true; }

extern "C" void* fn_0217b964(const void*) { return 0; }

extern "C" bool fn_0217b96c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217b980(void*) {}

extern "C" void* fn_0217b984(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217b98c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104880d0, data_104880d4, data_10036d30, Pointer,
                            data_104880c8, data_104880cc, data_10036d20, Pointer, data_104880c0,
                            data_104880c4, data_10036d10, Token, data_10485ed4, data_10486d3c,
                            data_10036d00, Token, data_10485ed0, data_10486d38, data_10036cf0);

extern "C" bool fn_0217b994(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
