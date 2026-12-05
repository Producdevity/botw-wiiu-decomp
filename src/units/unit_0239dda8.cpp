#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0239da4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0239dafc(void* p) { return true; }

extern "C" unsigned data_104bf008;

extern "C" float data_104bf00c;

extern "C" float data_104bf010;

extern "C" unsigned data_104bf014;

extern "C" const float data_100998f0;

extern "C" const float data_100998f4;

extern "C" void fn_0239dda8() {
    data_104bf008 = 0;
    data_104bf00c = data_100998f0;
    data_104bf010 = data_100998f4;
    data_104bf014 = 0x8004efu;
}

extern "C" bool fn_0239dde8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239ddf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239de00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239de0c(void* p) { return false; }

extern "C" bool fn_0239de14(void* p) { return false; }

extern "C" bool fn_0239de24(void* p) { return false; }

extern "C" bool fn_0239de2c(void* p) { return false; }

extern "C" bool fn_0239de34(void* p) { return true; }

extern "C" void* fn_0239de40(void*, void*) { return 0; }

extern "C" int fn_0239de48(const void*) { return 0; }

extern "C" bool fn_0239de50(void* p) { return true; }

extern "C" void* fn_0239de58(const void*) { return 0; }

extern "C" bool fn_0239de60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239de74(void*) {}

extern "C" void* fn_0239de78(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239e034(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a464, data_1048a468, data_100998c0, Token,
                            data_10485ed4, data_10486d3c, data_100998b0, Token, data_10485ed0,
                            data_10486d38, data_100998a0);

extern "C" bool fn_0239e03c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
