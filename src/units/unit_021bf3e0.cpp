#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021bec24(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bec78(void* p) { return true; }

extern "C" unsigned data_104a96b4;

extern "C" float data_104a96b8;

extern "C" float data_104a96bc;

extern "C" unsigned data_104a96c0;

extern "C" const float data_10042d44;

extern "C" const float data_10042d48;

extern "C" void fn_021bf3e0() {
    data_104a96b4 = 0;
    data_104a96b8 = data_10042d44;
    data_104a96bc = data_10042d48;
    data_104a96c0 = 0x8004efu;
}

extern "C" bool fn_021bf420(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bf464(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021bf4a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bf4b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bf4c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bf4cc(void* p) { return false; }

extern "C" bool fn_021bf4d4(void* p) { return false; }

extern "C" bool fn_021bf4dc(void* p) { return true; }

extern "C" bool fn_021bf4e4(void* p) { return false; }

extern "C" bool fn_021bf4ec(void* p) { return false; }

extern "C" bool fn_021bf4f4(void* p) { return true; }

extern "C" void* fn_021bf500(void*, void*) { return 0; }

extern "C" int fn_021bf508(const void*) { return 0; }

extern "C" bool fn_021bf510(void* p) { return true; }

extern "C" void* fn_021bf518(const void*) { return 0; }

extern "C" bool fn_021bf520(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bf534(void*) {}

extern "C" void* fn_021bf538(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bf860(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488538, data_1048853c, data_10042d00, Token,
                            data_10485ed4, data_10486d3c, data_10042cf0, Token, data_10485ed0,
                            data_10486d38, data_10042ce0);

extern "C" bool fn_021bf868(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
