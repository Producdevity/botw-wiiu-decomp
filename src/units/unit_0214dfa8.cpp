#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214d840(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0214d894(void* p) { return true; }

extern "C" unsigned data_104a2348;

extern "C" float data_104a234c;

extern "C" float data_104a2350;

extern "C" unsigned data_104a2354;

extern "C" const float data_1002e258;

extern "C" const float data_1002e25c;

extern "C" void fn_0214dfa8() {
    data_104a2348 = 0;
    data_104a234c = data_1002e258;
    data_104a2350 = data_1002e25c;
    data_104a2354 = 0x8004efu;
}

extern "C" bool fn_0214dfe8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214dff4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214e000(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214e00c(void* p) { return false; }

extern "C" bool fn_0214e014(void* p) { return false; }

extern "C" bool fn_0214e01c(void* p) { return true; }

extern "C" bool fn_0214e024(void* p) { return false; }

extern "C" bool fn_0214e02c(void* p) { return false; }

extern "C" bool fn_0214e034(void* p) { return true; }

extern "C" void* fn_0214e040(void*, void*) { return 0; }

extern "C" int fn_0214e048(const void*) { return 0; }

extern "C" bool fn_0214e050(void* p) { return true; }

extern "C" void* fn_0214e058(const void*) { return 0; }

extern "C" bool fn_0214e060(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214e074(void*) {}

extern "C" void* fn_0214e078(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214e230(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d68, data_10487d6c, data_1002e1f8, Token,
                            data_10485ed4, data_10486d3c, data_1002e1e8, Token, data_10485ed0,
                            data_10486d38, data_1002e1d8);

extern "C" bool fn_0214e238(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
