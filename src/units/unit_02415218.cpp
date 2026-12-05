#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02414de0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02414ec8(void* p) { return true; }

extern "C" unsigned data_104c5d00;

extern "C" float data_104c5d04;

extern "C" float data_104c5d08;

extern "C" unsigned data_104c5d0c;

extern "C" const float data_100ae2c0;

extern "C" const float data_100ae2c4;

extern "C" void fn_02415218() {
    data_104c5d00 = 0;
    data_104c5d04 = data_100ae2c0;
    data_104c5d08 = data_100ae2c4;
    data_104c5d0c = 0x8004efu;
}

extern "C" bool fn_02415258(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02415264(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02415270(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241527c(void* p) { return false; }

extern "C" bool fn_02415284(void* p) { return false; }

extern "C" bool fn_0241528c(void* p) { return true; }

extern "C" bool fn_02415294(void* p) { return false; }

extern "C" bool fn_0241529c(void* p) { return false; }

extern "C" bool fn_024152a4(void* p) { return true; }

extern "C" void* fn_024152b0(void*, void*) { return 0; }

extern "C" int fn_024152b8(const void*) { return 0; }

extern "C" bool fn_024152c0(void* p) { return true; }

extern "C" void* fn_024152c8(const void*) { return 0; }

extern "C" bool fn_024152d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024152e4(void*) {}

extern "C" void* fn_024152e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_024152f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab0c, data_1048ab10, data_100ae264, Token,
                            data_10485ed4, data_10486d3c, data_100ae254, Token, data_10485ed0,
                            data_10486d38, data_100ae244);

extern "C" bool fn_024152f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
