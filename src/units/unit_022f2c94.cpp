#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104b59fc;

extern "C" float data_104b5a00;

extern "C" float data_104b5a04;

extern "C" unsigned data_104b5a08;

extern "C" const float data_1007ba0c;

extern "C" const float data_1007b9dc;

extern "C" void fn_022f2c94() {
    data_104b59fc = 0;
    data_104b5a00 = data_1007ba0c;
    data_104b5a04 = data_1007b9dc;
    data_104b5a08 = 0x8004efu;
}

extern "C" bool fn_022f2cd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f2ce0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f2cec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f2cf8(void* p) { return false; }

extern "C" bool fn_022f2d00(void* p) { return false; }

extern "C" bool fn_022f2d08(void* p) { return true; }

extern "C" bool fn_022f2d10(void* p) { return false; }

extern "C" bool fn_022f2d18(void* p) { return false; }

extern "C" bool fn_022f2d20(void* p) { return true; }

extern "C" void* fn_022f2d2c(void*, void*) { return 0; }

extern "C" int fn_022f2d34(const void*) { return 0; }

extern "C" bool fn_022f2d3c(void* p) { return true; }

extern "C" void* fn_022f2d44(const void*) { return 0; }

extern "C" bool fn_022f2d4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f2d60(void*) {}

extern "C" void* fn_022f2d64(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f2d6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489a30, data_10489a34, data_1007b98c, Token,
                            data_10485ed4, data_10486d3c, data_1007b97c, Token, data_10485ed0,
                            data_10486d38, data_1007b96c);

extern "C" bool fn_022f2d74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
