#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02127ab8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02127b0c(void* p) { return true; }

extern "C" unsigned data_104a05a0;

extern "C" float data_104a05a4;

extern "C" float data_104a05a8;

extern "C" unsigned data_104a05ac;

extern "C" const float data_10027dfc;

extern "C" const float data_10027e00;

extern "C" void fn_02128cb4() {
    data_104a05a0 = 0;
    data_104a05a4 = data_10027dfc;
    data_104a05a8 = data_10027e00;
    data_104a05ac = 0x8004efu;
}

extern "C" bool fn_02128cf4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02128d38(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02128d7c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02128dc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02128dcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02128dd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02128de4(void* p) { return false; }

extern "C" bool fn_02128dec(void* p) { return false; }

extern "C" bool fn_02128df4(void* p) { return true; }

extern "C" bool fn_02128dfc(void* p) { return false; }

extern "C" bool fn_02128e04(void* p) { return true; }

extern "C" void* fn_02128e10(void*, void*) { return 0; }

extern "C" int fn_02128e18(const void*) { return 0; }

extern "C" bool fn_02128e20(void* p) { return true; }

extern "C" void* fn_02128e28(const void*) { return 0; }

extern "C" bool fn_02128e30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02128e44(void*) {}

extern "C" void* fn_02128e48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02129300(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ad0, data_10487acc, data_10027d18, Token,
                            data_10485ed4, data_10486d3c, data_10027d08, Token, data_10485ed0,
                            data_10486d38, data_10027cf8);

extern "C" bool fn_02129308(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
