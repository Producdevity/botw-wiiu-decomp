#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02459554(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024596d0(void* p) { return true; }

extern "C" unsigned data_104c884c;

extern "C" float data_104c8850;

extern "C" float data_104c8854;

extern "C" unsigned data_104c8858;

extern "C" const float data_100ba620;

extern "C" const float data_100ba624;

extern "C" void fn_0245997c() {
    data_104c884c = 0;
    data_104c8850 = data_100ba620;
    data_104c8854 = data_100ba624;
    data_104c8858 = 0x8004efu;
}

extern "C" bool fn_024599bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024599c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024599d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024599e0(void* p) { return false; }

extern "C" bool fn_024599e8(void* p) { return false; }

extern "C" bool fn_024599f8(void* p) { return false; }

extern "C" bool fn_02459a00(void* p) { return false; }

extern "C" bool fn_02459a08(void* p) { return true; }

extern "C" void* fn_02459a14(void*, void*) { return 0; }

extern "C" int fn_02459a1c(const void*) { return 0; }

extern "C" bool fn_02459a24(void* p) { return true; }

extern "C" void* fn_02459a2c(const void*) { return 0; }

extern "C" bool fn_02459a34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02459a48(void*) {}

extern "C" void* fn_02459a4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02459c08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af14, data_1048af18, data_100ba5c8, Token,
                            data_10485ed4, data_10486d3c, data_100ba5b8, Token, data_10485ed0,
                            data_10486d38, data_100ba5a8);

extern "C" bool fn_02459c10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
