#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022980cc(void* p) { return true; }

extern "C" void fn_02297c74(void* object, unsigned flags);

extern "C" void fn_02298220(void* object, unsigned flags) {
    teardown::destroy<fn_02297c74, 0, 0>(object, flags);
}

extern "C" unsigned data_104b29b8;

extern "C" float data_104b29bc;

extern "C" float data_104b29c0;

extern "C" unsigned data_104b29c4;

extern "C" const float data_1006e2b0;

extern "C" const float data_1006e2b4;

extern "C" void fn_0229842c() {
    data_104b29b8 = 0;
    data_104b29bc = data_1006e2b0;
    data_104b29c0 = data_1006e2b4;
    data_104b29c4 = 0x8004efu;
}

extern "C" bool fn_0229846c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022984b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022984bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022984c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022984d4(void* p) { return false; }

extern "C" bool fn_022984dc(void* p) { return false; }

extern "C" bool fn_022984e4(void* p) { return true; }

extern "C" bool fn_022984ec(void* p) { return false; }

extern "C" bool fn_022984f4(void* p) { return false; }

extern "C" bool fn_022984fc(void* p) { return true; }

extern "C" void* fn_02298508(void*, void*) { return 0; }

extern "C" int fn_02298510(const void*) { return 0; }

extern "C" bool fn_02298518(void* p) { return true; }

extern "C" void* fn_02298520(const void*) { return 0; }

extern "C" bool fn_02298528(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229853c(void*) {}

extern "C" void* fn_02298540(const void*, unsigned int) { return 0; }

extern "C" bool fn_022986d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022986e0, Token, data_10489540, data_10489544,
                            data_1006e280, Token, data_104894f8, data_104894fc, data_1006e228,
                            Pointer, data_104894f0, data_104894f4, data_1006e218, Token,
                            data_104894e8, data_104894ec, data_1006e208, Token, data_104894e0,
                            data_104894e4, data_1006e1f8, Pointer, data_10485ed4, data_10486d3c,
                            data_1006e1e8, Token, data_10485ed0, data_10486d38, data_1006e1d8);

extern "C" bool fn_022986e0(const void*, const RuntimeTag* other) {
    return RuntimeType_022986e0::isDerivedFrom(other);
}
