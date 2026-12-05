#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020913ec(void* p) { *((unsigned char*)p + 36) = 0; }

extern "C" unsigned data_1049ca24;

extern "C" float data_1049ca28;

extern "C" float data_1049ca2c;

extern "C" unsigned data_1049ca30;

extern "C" const float data_10011d20;

extern "C" const float data_10011d24;

extern "C" void fn_020917ac() {
    data_1049ca24 = 0;
    data_1049ca28 = data_10011d20;
    data_1049ca2c = data_10011d24;
    data_1049ca30 = 0x8004efu;
}

extern "C" void* fn_020917ec(void* p) { return (char*)p + 28; }

extern "C" bool fn_020917f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02091800(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0209180c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02091818(void* p) { return false; }

extern "C" bool fn_02091820(void* p) { return false; }

extern "C" bool fn_02091828(void* p) { return true; }

extern "C" bool fn_02091830(void* p) { return false; }

extern "C" bool fn_02091838(void* p) { return true; }

extern "C" void* fn_02091844(void*, void*) { return 0; }

extern "C" int fn_0209184c(const void*) { return 0; }

extern "C" bool fn_02091854(void* p) { return true; }

extern "C" void* fn_0209185c(const void*) { return 0; }

extern "C" bool fn_02091864(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02091878(void*) {}

extern "C" void* fn_0209187c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02091884(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487184, data_10487188, data_10011d00, Pointer,
                            data_10486d78, data_10486e2c, data_10011cf0, Pointer, data_10485ed4,
                            data_10486d3c, data_10011ce0, Pointer, data_10485ed0, data_10486d38,
                            data_10011cd0);

extern "C" bool fn_0209188c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
