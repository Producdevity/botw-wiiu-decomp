#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214f484(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0214f4d8(void* p) { return true; }

extern "C" unsigned data_104a238c;

extern "C" float data_104a2390;

extern "C" float data_104a2394;

extern "C" unsigned data_104a2398;

extern "C" const float data_1002e778;

extern "C" const float data_1002e77c;

extern "C" void fn_0214f990() {
    data_104a238c = 0;
    data_104a2390 = data_1002e778;
    data_104a2394 = data_1002e77c;
    data_104a2398 = 0x8004efu;
}

extern "C" bool fn_0214f9d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214f9dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214f9e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214f9f4(void* p) { return false; }

extern "C" bool fn_0214f9fc(void* p) { return false; }

extern "C" bool fn_0214fa04(void* p) { return true; }

extern "C" bool fn_0214fa0c(void* p) { return false; }

extern "C" bool fn_0214fa14(void* p) { return false; }

extern "C" bool fn_0214fa1c(void* p) { return true; }

extern "C" void* fn_0214fa28(void*, void*) { return 0; }

extern "C" int fn_0214fa30(const void*) { return 0; }

extern "C" bool fn_0214fa38(void* p) { return true; }

extern "C" void* fn_0214fa40(const void*) { return 0; }

extern "C" bool fn_0214fa48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214fa5c(void*) {}

extern "C" void* fn_0214fa60(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214fa68(void*, const void*) { return true; }

extern "C" void* fn_0214fa70(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d80, data_10487d84, data_1002e6fc, Token,
                            data_10485ed4, data_10486d3c, data_1002e6bc, Token, data_10485ed0,
                            data_10486d38, data_1002e6ac);

extern "C" bool fn_0214fa78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
