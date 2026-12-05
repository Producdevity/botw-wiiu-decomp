#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032c72e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032c7334(void* p) { return true; }

extern "C" void fn_032c7ac4() {}

extern "C" unsigned data_1054d27c;

extern "C" float data_1054d280;

extern "C" float data_1054d284;

extern "C" unsigned data_1054d288;

extern "C" const float data_102a7ad0;

extern "C" const float data_102a7ad4;

extern "C" void fn_032c7cec() {
    data_1054d27c = 0;
    data_1054d280 = data_102a7ad0;
    data_1054d284 = data_102a7ad4;
    data_1054d288 = 0x8004efu;
}

extern "C" bool fn_032c7d2c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_032c7d70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c7d7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c7d88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c7d94(void* p) { return false; }

extern "C" bool fn_032c7d9c(void* p) { return false; }

extern "C" bool fn_032c7da4(void* p) { return true; }

extern "C" bool fn_032c7dac(void* p) { return false; }

extern "C" bool fn_032c7db4(void* p) { return false; }

extern "C" bool fn_032c7dbc(void* p) { return true; }

extern "C" void* fn_032c7dc8(void*, void*) { return 0; }

extern "C" int fn_032c7dd0(const void*) { return 0; }

extern "C" bool fn_032c7dd8(void* p) { return true; }

extern "C" void* fn_032c7de0(const void*) { return 0; }

extern "C" bool fn_032c7de8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c7dfc(void*) {}

extern "C" void* fn_032c7e00(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c7f98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488110, data_10488114, data_102a7a2c, Token,
                            data_10485ed4, data_10486d3c, data_102a7a1c, Token, data_10485ed0,
                            data_10486d38, data_102a7a0c);

extern "C" bool fn_032c7fa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
