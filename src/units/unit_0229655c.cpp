#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0229897c(void* object, unsigned flags);

extern "C" void fn_02296188(void* object, unsigned flags) {
    teardown::destroy<fn_0229897c, 0, 0>(object, flags);
}

extern "C" bool fn_022965b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022965bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022965c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022965d4(void* p) { return false; }

extern "C" bool fn_022965dc(void* p) { return false; }

extern "C" bool fn_022965e4(void* p) { return true; }

extern "C" bool fn_022965ec(void* p) { return false; }

extern "C" bool fn_022965f4(void* p) { return false; }

extern "C" bool fn_022965fc(void* p) { return true; }

extern "C" void* fn_02296608(void*, void*) { return 0; }

extern "C" int fn_02296610(const void*) { return 0; }

extern "C" bool fn_02296618(void* p) { return true; }

extern "C" void* fn_02296620(const void*) { return 0; }

extern "C" bool fn_02296628(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229663c(void*) {}

extern "C" void* fn_02296640(const void*, unsigned int) { return 0; }

extern "C" bool fn_02296648(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489518, data_1048951c, data_1006d854, Pointer,
                            data_104894e8, data_104894ec, data_1006d844, Pointer, data_104894e0,
                            data_104894e4, data_1006d834, Token, data_10485ed4, data_10486d3c,
                            data_1006d824, Token, data_10485ed0, data_10486d38, data_1006d814);

extern "C" bool fn_02296650(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
