#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f5e78(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

// Observed behavior: set bit 2 in byte at offset 11. Original types and names are unknown.
extern "C" void fn_021f5ecc(unsigned char* object) { object[11] |= 4; }

extern "C" unsigned data_104ab7f4;

extern "C" float data_104ab7f8;

extern "C" float data_104ab7fc;

extern "C" unsigned data_104ab800;

extern "C" const float data_1004f048;

extern "C" const float data_1004f04c;

extern "C" void fn_021f604c() {
    data_104ab7f4 = 0;
    data_104ab7f8 = data_1004f048;
    data_104ab7fc = data_1004f04c;
    data_104ab800 = 0x8004efu;
}

extern "C" bool fn_021f608c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f6098(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f60a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f60b0(void* p) { return false; }

extern "C" bool fn_021f60b8(void* p) { return false; }

extern "C" bool fn_021f60c0(void* p) { return true; }

extern "C" bool fn_021f60c8(void* p) { return true; }

extern "C" bool fn_021f60d4(void* p) { return false; }

extern "C" bool fn_021f60dc(void* p) { return false; }

extern "C" bool fn_021f60e4(void* p) { return true; }

extern "C" void* fn_021f60f0(void*, void*) { return 0; }

extern "C" int fn_021f60f8(const void*) { return 0; }

extern "C" bool fn_021f6100(void* p) { return true; }

extern "C" void* fn_021f6108(const void*) { return 0; }

extern "C" bool fn_021f6110(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f6124(void*) {}

extern "C" void* fn_021f6128(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f6134(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488978, data_1048897c, data_1004efd8, Token,
                            data_10485ed4, data_10486d3c, data_1004efc8, Token, data_10485ed0,
                            data_10486d38, data_1004efb8);

extern "C" bool fn_021f613c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
