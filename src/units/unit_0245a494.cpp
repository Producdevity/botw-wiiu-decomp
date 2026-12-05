#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02459d90(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0245a1e8(void* p) { return true; }

extern "C" unsigned data_104c885c;

extern "C" float data_104c8860;

extern "C" float data_104c8864;

extern "C" unsigned data_104c8868;

extern "C" const float data_100ba7b0;

extern "C" const float data_100ba7b4;

extern "C" void fn_0245a494() {
    data_104c885c = 0;
    data_104c8860 = data_100ba7b0;
    data_104c8864 = data_100ba7b4;
    data_104c8868 = 0x8004efu;
}

extern "C" bool fn_0245a4d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245a4e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245a4ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245a4f8(void* p) { return false; }

extern "C" bool fn_0245a500(void* p) { return false; }

extern "C" bool fn_0245a510(void* p) { return false; }

extern "C" bool fn_0245a518(void* p) { return false; }

extern "C" bool fn_0245a520(void* p) { return true; }

extern "C" void* fn_0245a52c(void*, void*) { return 0; }

extern "C" int fn_0245a534(const void*) { return 0; }

extern "C" bool fn_0245a53c(void* p) { return true; }

extern "C" void* fn_0245a544(const void*) { return 0; }

extern "C" bool fn_0245a54c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245a560(void*) {}

extern "C" void* fn_0245a564(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245a720(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af1c, data_1048af20, data_100ba748, Token,
                            data_10485ed4, data_10486d3c, data_100ba738, Token, data_10485ed0,
                            data_10486d38, data_100ba728);

extern "C" bool fn_0245a728(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
