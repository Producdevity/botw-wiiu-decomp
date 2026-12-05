#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0229535c(void* p) { return true; }

extern "C" void fn_02295368(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02297c74(void* object, unsigned flags);

extern "C" void fn_02295450(void* object, unsigned flags) {
    teardown::destroy<fn_02297c74, 0, 0>(object, flags);
}

extern "C" unsigned data_104b290c;

extern "C" float data_104b2910;

extern "C" float data_104b2914;

extern "C" unsigned data_104b2918;

extern "C" const float data_1006d540;

extern "C" const float data_1006d544;

extern "C" void fn_022954c4() {
    data_104b290c = 0;
    data_104b2910 = data_1006d540;
    data_104b2914 = data_1006d544;
    data_104b2918 = 0x8004efu;
}

extern "C" bool fn_02295504(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02295510(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229551c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02295528(void* p) { return false; }

extern "C" bool fn_02295530(void* p) { return false; }

extern "C" bool fn_02295538(void* p) { return true; }

extern "C" bool fn_02295540(void* p) { return false; }

extern "C" bool fn_02295548(void* p) { return false; }

extern "C" bool fn_02295550(void* p) { return true; }

extern "C" void* fn_0229555c(void*, void*) { return 0; }

extern "C" int fn_02295564(const void*) { return 0; }

extern "C" bool fn_0229556c(void* p) { return true; }

extern "C" void* fn_02295574(const void*) { return 0; }

extern "C" bool fn_0229557c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02295590(void*) {}

extern "C" void* fn_02295594(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229559c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022955a4, Token, data_10489500, data_10489504,
                            data_1006d518, Token, data_104894f8, data_104894fc, data_1006d4f0,
                            Pointer, data_104894f0, data_104894f4, data_1006d4e0, Token,
                            data_104894e8, data_104894ec, data_1006d4d0, Token, data_104894e0,
                            data_104894e4, data_1006d4c0, Pointer, data_10485ed4, data_10486d3c,
                            data_1006d4b0, Token, data_10485ed0, data_10486d38, data_1006d4a0);

extern "C" bool fn_022955a4(const void*, const RuntimeTag* other) {
    return RuntimeType_022955a4::isDerivedFrom(other);
}
