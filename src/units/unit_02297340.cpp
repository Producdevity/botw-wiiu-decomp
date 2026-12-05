#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022970f0(void* p) { return false; }

extern "C" bool fn_02297394(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022973a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022973ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022973b8(void* p) { return false; }

extern "C" bool fn_022973c0(void* p) { return false; }

extern "C" bool fn_022973c8(void* p) { return true; }

extern "C" bool fn_022973d0(void* p) { return false; }

extern "C" bool fn_022973d8(void* p) { return false; }

extern "C" bool fn_022973e0(void* p) { return true; }

extern "C" void* fn_022973ec(void*, void*) { return 0; }

extern "C" int fn_022973f4(const void*) { return 0; }

extern "C" bool fn_022973fc(void* p) { return true; }

extern "C" void* fn_02297404(const void*) { return 0; }

extern "C" bool fn_0229740c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02297420(void*) {}

extern "C" void* fn_02297424(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229742c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489530, data_10489534, data_1006dd48, Token,
                            data_10489528, data_1048952c, data_1006dd38, Token, data_104894f8,
                            data_104894fc, data_1006dd10, Token, data_104894f0, data_104894f4,
                            data_1006dd00, Token, data_104894e8, data_104894ec, data_1006dcf0,
                            Token, data_104894e0, data_104894e4, data_1006dce0, Pointer,
                            data_10485ed4, data_10486d3c, data_1006dcd0, Token, data_10485ed0,
                            data_10486d38, data_1006dcc0);

extern "C" bool fn_02297434(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
