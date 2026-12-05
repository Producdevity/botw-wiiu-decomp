#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0245bccc(void* p) { return true; }

extern "C" unsigned data_104c8894;

extern "C" float data_104c8898;

extern "C" float data_104c889c;

extern "C" unsigned data_104c88a0;

extern "C" const float data_100bab94;

extern "C" const float data_100bab98;

extern "C" void fn_0245c200() {
    data_104c8894 = 0;
    data_104c8898 = data_100bab94;
    data_104c889c = data_100bab98;
    data_104c88a0 = 0x8004efu;
}

extern "C" bool fn_0245c240(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245c24c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245c258(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245c264(void* p) { return false; }

extern "C" bool fn_0245c26c(void* p) { return false; }

extern "C" bool fn_0245c274(void* p) { return true; }

extern "C" bool fn_0245c27c(void* p) { return false; }

extern "C" bool fn_0245c284(void* p) { return false; }

extern "C" bool fn_0245c28c(void* p) { return true; }

extern "C" void* fn_0245c298(void*, void*) { return 0; }

extern "C" int fn_0245c2a0(const void*) { return 0; }

extern "C" bool fn_0245c2a8(void* p) { return true; }

extern "C" void* fn_0245c2b0(const void*) { return 0; }

extern "C" bool fn_0245c2b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245c2cc(void*) {}

extern "C" void* fn_0245c2d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245c2d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af38, data_1048af34, data_100bab1c, Token,
                            data_10485ed4, data_10486d3c, data_100bab0c, Token, data_10485ed0,
                            data_10486d38, data_100baafc);

extern "C" bool fn_0245c2e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
