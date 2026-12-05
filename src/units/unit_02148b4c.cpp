#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104a1fd8;

extern "C" float data_104a1fdc;

extern "C" float data_104a1fe0;

extern "C" unsigned data_104a1fe4;

extern "C" const float data_1002d18c;

extern "C" const float data_1002d190;

extern "C" void fn_02148b4c() {
    data_104a1fd8 = 0;
    data_104a1fdc = data_1002d18c;
    data_104a1fe0 = data_1002d190;
    data_104a1fe4 = 0x8004efu;
}

extern "C" void* fn_02148b8c(void* p) { return (char*)p + 28; }

extern "C" bool fn_02148b94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02148ba0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02148bac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02148bb8(void* p) { return false; }

extern "C" bool fn_02148bc0(void* p) { return false; }

extern "C" bool fn_02148bc8(void* p) { return true; }

extern "C" bool fn_02148bd0(void* p) { return false; }

extern "C" bool fn_02148bd8(void* p) { return true; }

extern "C" void* fn_02148be4(void*, void*) { return 0; }

extern "C" int fn_02148bec(const void*) { return 0; }

extern "C" bool fn_02148bf4(void* p) { return true; }

extern "C" void* fn_02148bfc(const void*) { return 0; }

extern "C" bool fn_02148c04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02148c18(void*) {}

extern "C" void* fn_02148c1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02148c24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487cf8, data_10487cfc, data_1002d17c, Pointer,
                            data_10486d78, data_10486e2c, data_1002d16c, Pointer, data_10485ed4,
                            data_10486d3c, data_1002d15c, Pointer, data_10485ed0, data_10486d38,
                            data_1002d14c);

extern "C" bool fn_02148c34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
