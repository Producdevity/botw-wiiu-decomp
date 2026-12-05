#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0245661c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02456788(void* p) { return true; }

extern "C" unsigned data_104c8808;

extern "C" float data_104c880c;

extern "C" float data_104c8810;

extern "C" unsigned data_104c8814;

extern "C" const float data_100ba008;

extern "C" const float data_100ba00c;

extern "C" void fn_02456c98() {
    data_104c8808 = 0;
    data_104c880c = data_100ba008;
    data_104c8810 = data_100ba00c;
    data_104c8814 = 0x8004efu;
}

extern "C" bool fn_02456cd8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02456d1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02456d28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02456d34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02456d40(void* p) { return false; }

extern "C" bool fn_02456d48(void* p) { return false; }

extern "C" bool fn_02456d58(void* p) { return false; }

extern "C" bool fn_02456d60(void* p) { return false; }

extern "C" bool fn_02456d68(void* p) { return true; }

extern "C" void* fn_02456d74(void*, void*) { return 0; }

extern "C" int fn_02456d7c(const void*) { return 0; }

extern "C" bool fn_02456d84(void* p) { return true; }

extern "C" void* fn_02456d8c(const void*) { return 0; }

extern "C" bool fn_02456d94(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02456da8(void*) {}

extern "C" void* fn_02456dac(const void*, unsigned int) { return 0; }

extern "C" bool fn_02456f48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aef4, data_1048aef8, data_100b9f84, Token,
                            data_10485ed4, data_10486d3c, data_100b9f74, Token, data_10485ed0,
                            data_10486d38, data_100b9f64);

extern "C" bool fn_02456f50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
