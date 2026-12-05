#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244ce84(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x40);
        fn_030eb73c(static_cast<unsigned char*>(object) + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104c7e7c;

extern "C" float data_104c7e80;

extern "C" float data_104c7e84;

extern "C" unsigned data_104c7e88;

extern "C" const float data_100b8ae4;

extern "C" const float data_100b8ae8;

extern "C" void fn_0244d0f8() {
    data_104c7e7c = 0;
    data_104c7e80 = data_100b8ae4;
    data_104c7e84 = data_100b8ae8;
    data_104c7e88 = 0x8004efu;
}

extern "C" bool fn_0244d138(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244d144(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244d150(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244d15c(void* p) { return false; }

extern "C" bool fn_0244d164(void* p) { return false; }

extern "C" bool fn_0244d16c(void* p) { return true; }

extern "C" bool fn_0244d17c(void* p) { return false; }

extern "C" bool fn_0244d184(void* p) { return false; }

extern "C" bool fn_0244d18c(void* p) { return true; }

extern "C" void* fn_0244d198(void*, void*) { return 0; }

extern "C" int fn_0244d1a0(const void*) { return 0; }

extern "C" bool fn_0244d1a8(void* p) { return true; }

extern "C" void* fn_0244d1b0(const void*) { return 0; }

extern "C" bool fn_0244d1b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244d1cc(void*) {}

extern "C" void* fn_0244d1d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244d1dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae8c, data_1048ae90, data_100b8ab0, Token,
                            data_10485ed4, data_10486d3c, data_100b8aa0, Token, data_10485ed0,
                            data_10486d38, data_100b8a90);

extern "C" bool fn_0244d1e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
