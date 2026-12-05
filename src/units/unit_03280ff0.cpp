#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_1054cb00;

extern "C" float data_1054cb04;

extern "C" float data_1054cb08;

extern "C" unsigned data_1054cb0c;

extern "C" const float data_1029f430;

extern "C" const float data_1029f434;

extern "C" void fn_03280ff0() {
    data_1054cb00 = 0;
    data_1054cb04 = data_1029f430;
    data_1054cb08 = data_1029f434;
    data_1054cb0c = 0x8004efu;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" unsigned char data_1029f538[];

extern "C" void fn_03281030(void* self, int flags) {
    unsigned char* vtable = data_1029f538;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_030eb73c((char*)self + 4, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_03281090(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0328109c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032810a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032810b4(void* p) { return false; }

extern "C" bool fn_032810bc(void* p) { return false; }

extern "C" bool fn_032810c4(void* p) { return true; }

extern "C" bool fn_032810cc(void* p) { return true; }

extern "C" bool fn_032810dc(void* p) { return false; }

extern "C" bool fn_032810e4(void* p) { return true; }

extern "C" void* fn_032810f0(void*, void*) { return 0; }

extern "C" int fn_032810f8(const void*) { return 0; }

extern "C" bool fn_03281100(void* p) { return true; }

extern "C" void* fn_03281108(const void*) { return 0; }

extern "C" bool fn_03281110(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03281124(void*) {}

extern "C" void* fn_03281128(const void*, unsigned int) { return 0; }

extern "C" bool fn_03281130(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487644, data_10487648, data_1029f420, Token,
                            data_10485ed4, data_10486d3c, data_1029f410, Token, data_10485ed0,
                            data_10486d38, data_1029f400);

extern "C" bool fn_03281170(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
