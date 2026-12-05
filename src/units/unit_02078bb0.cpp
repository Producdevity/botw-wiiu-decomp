#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02078648(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0207869c(void*) { return true; }

extern "C" unsigned data_1049b8e4;

extern "C" float data_1049b8e8;

extern "C" float data_1049b8ec;

extern "C" unsigned data_1049b8f0;

extern "C" const float data_1000d6f4;

extern "C" const float data_1000d6f8;

extern "C" void fn_02078bb0() {
    data_1049b8e4 = 0;
    data_1049b8e8 = data_1000d6f4;
    data_1049b8ec = data_1000d6f8;
    data_1049b8f0 = 0x8004efu;
}

extern "C" bool fn_02078bf0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02078c34(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02078c78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02078c84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02078c90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02078c9c(void*) { return false; }

extern "C" bool fn_02078ca4(void*) { return false; }

extern "C" bool fn_02078cac(void*) { return true; }

extern "C" bool fn_02078cb4(void*) { return false; }

extern "C" bool fn_02078cbc(void*) { return false; }

extern "C" bool fn_02078cc4(void*) { return true; }

extern "C" void* fn_02078cd0(void*, void*) { return 0; }

extern "C" int fn_02078cd8(const void*) { return 0; }

extern "C" bool fn_02078ce0(void*) { return true; }

extern "C" void* fn_02078ce8(const void*) { return 0; }

extern "C" bool fn_02078cf0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02078d04(void*) {}

extern "C" void* fn_02078d08(const void*, unsigned int) { return 0; }

extern "C" bool fn_02079030(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f0c, data_10486f10, data_1000d6a4, Token,
                            data_10485ed4, data_10486d3c, data_1000d694, Token, data_10485ed0,
                            data_10486d38, data_1000d684);

extern "C" bool fn_02079038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
