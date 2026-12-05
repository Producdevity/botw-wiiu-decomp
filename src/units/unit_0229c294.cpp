#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02297c74(void* object, unsigned flags);

extern "C" void fn_0229c220(void* object, unsigned flags) {
    teardown::destroy<fn_02297c74, 0, 0>(object, flags);
}

extern "C" unsigned data_104b2b70;

extern "C" float data_104b2b74;

extern "C" float data_104b2b78;

extern "C" unsigned data_104b2b7c;

extern "C" const float data_1006f2fc;

extern "C" const float data_1006f300;

extern "C" void fn_0229c294() {
    data_104b2b70 = 0;
    data_104b2b74 = data_1006f2fc;
    data_104b2b78 = data_1006f300;
    data_104b2b7c = 0x8004efu;
}

extern "C" bool fn_0229c2d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229c2e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229c2ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229c2f8(void* p) { return false; }

extern "C" bool fn_0229c300(void* p) { return false; }

extern "C" bool fn_0229c308(void* p) { return true; }

extern "C" bool fn_0229c310(void* p) { return false; }

extern "C" bool fn_0229c318(void* p) { return false; }

extern "C" bool fn_0229c320(void* p) { return true; }

extern "C" void* fn_0229c32c(void*, void*) { return 0; }

extern "C" int fn_0229c334(const void*) { return 0; }

extern "C" bool fn_0229c33c(void* p) { return true; }

extern "C" void* fn_0229c344(const void*) { return 0; }

extern "C" bool fn_0229c34c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229c360(void*) {}

extern "C" void* fn_0229c364(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229c36c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0229c374, Token, data_10489580, data_10489584,
                            data_1006f2d4, Token, data_104894f8, data_104894fc, data_1006f2ac,
                            Pointer, data_104894f0, data_104894f4, data_1006f29c, Token,
                            data_104894e8, data_104894ec, data_1006f28c, Token, data_104894e0,
                            data_104894e4, data_1006f27c, Pointer, data_10485ed4, data_10486d3c,
                            data_1006f26c, Token, data_10485ed0, data_10486d38, data_1006f25c);

extern "C" bool fn_0229c374(const void*, const RuntimeTag* other) {
    return RuntimeType_0229c374::isDerivedFrom(other);
}
