#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_031128f0(void* p) { return true; }

extern "C" unsigned data_1054b0c8;

extern "C" float data_1054b0cc;

extern "C" float data_1054b0d0;

extern "C" unsigned data_1054b0d4;

extern "C" const float data_102812c8;

extern "C" const float data_102812cc;

extern "C" void fn_03112a68() {
    data_1054b0c8 = 0;
    data_1054b0cc = data_102812c8;
    data_1054b0d0 = data_102812cc;
    data_1054b0d4 = 0x8004efu;
}

extern "C" bool fn_03112aa8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03112ab4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03112ac0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03112acc(void* p) { return false; }

extern "C" bool fn_03112ad4(void* p) { return false; }

extern "C" bool fn_03112ae4(void* p) { return false; }

extern "C" bool fn_03112aec(void* p) { return false; }

extern "C" bool fn_03112af4(void* p) { return true; }

extern "C" void* fn_03112b00(void*, void*) { return 0; }

extern "C" int fn_03112b08(const void*) { return 0; }

extern "C" bool fn_03112b10(void* p) { return true; }

extern "C" void* fn_03112b18(const void*) { return 0; }

extern "C" bool fn_03112b20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03112b34(void*) {}

extern "C" void* fn_03112b38(const void*, unsigned int) { return 0; }

extern "C" bool fn_03112cf4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fcfc, data_104925d0, data_1028129c, Token,
                            data_10485ed4, data_10486d3c, data_1028128c, Token, data_10485ed0,
                            data_10486d38, data_1028127c);

extern "C" bool fn_03112cfc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
