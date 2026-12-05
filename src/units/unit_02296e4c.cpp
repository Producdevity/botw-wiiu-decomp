#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02297c74(void* object, unsigned flags);

extern "C" void fn_02296dd8(void* object, unsigned flags) {
    teardown::destroy<fn_02297c74, 0, 0>(object, flags);
}

extern "C" unsigned data_104b296c;

extern "C" float data_104b2970;

extern "C" float data_104b2974;

extern "C" unsigned data_104b2978;

extern "C" const float data_1006dbb0;

extern "C" const float data_1006dbb4;

extern "C" void fn_02296e4c() {
    data_104b296c = 0;
    data_104b2970 = data_1006dbb0;
    data_104b2974 = data_1006dbb4;
    data_104b2978 = 0x8004efu;
}

extern "C" bool fn_02296e8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02296e98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02296ea4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02296eb0(void* p) { return false; }

extern "C" bool fn_02296eb8(void* p) { return false; }

extern "C" bool fn_02296ec0(void* p) { return true; }

extern "C" bool fn_02296ec8(void* p) { return false; }

extern "C" bool fn_02296ed0(void* p) { return false; }

extern "C" bool fn_02296ed8(void* p) { return true; }

extern "C" void* fn_02296ee4(void*, void*) { return 0; }

extern "C" int fn_02296eec(const void*) { return 0; }

extern "C" bool fn_02296ef4(void* p) { return true; }

extern "C" void* fn_02296efc(const void*) { return 0; }

extern "C" bool fn_02296f04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02296f18(void*) {}

extern "C" void* fn_02296f1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02296f24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02296f2c, Token, data_10489520, data_10489524,
                            data_1006db88, Token, data_104894f8, data_104894fc, data_1006db60,
                            Pointer, data_104894f0, data_104894f4, data_1006db50, Token,
                            data_104894e8, data_104894ec, data_1006db40, Token, data_104894e0,
                            data_104894e4, data_1006db30, Pointer, data_10485ed4, data_10486d3c,
                            data_1006db20, Token, data_10485ed0, data_10486d38, data_1006db10);

extern "C" bool fn_02296f2c(const void*, const RuntimeTag* other) {
    return RuntimeType_02296f2c::isDerivedFrom(other);
}
