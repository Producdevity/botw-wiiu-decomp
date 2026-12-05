#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0326a7bc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0326a810(void* p) { return true; }

extern "C" unsigned data_1054c97c;

extern "C" float data_1054c980;

extern "C" float data_1054c984;

extern "C" unsigned data_1054c988;

extern "C" const float data_1029b11c;

extern "C" const float data_1029b14c;

extern "C" void fn_0326aa50() {
    data_1054c97c = 0;
    data_1054c980 = data_1029b11c;
    data_1054c984 = data_1029b14c;
    data_1054c988 = 0x8004efu;
}

extern "C" bool fn_0326aa90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326aa9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326aaa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326aab4(void* p) { return false; }

extern "C" bool fn_0326aabc(void* p) { return false; }

extern "C" bool fn_0326aac4(void* p) { return true; }

extern "C" bool fn_0326aacc(void* p) { return false; }

extern "C" bool fn_0326aad4(void* p) { return false; }

extern "C" bool fn_0326aadc(void* p) { return true; }

extern "C" void* fn_0326aae8(void*, void*) { return 0; }

extern "C" int fn_0326aaf0(const void*) { return 0; }

extern "C" bool fn_0326aaf8(void* p) { return true; }

extern "C" void* fn_0326ab00(const void*) { return 0; }

extern "C" bool fn_0326ab08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326ab1c(void*) {}

extern "C" void* fn_0326ab20(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326ab28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe30, data_10492928, data_1029b108, Token,
                            data_10485ed4, data_10486d3c, data_1029b0f8, Token, data_10485ed0,
                            data_10486d38, data_1029b0e8);

extern "C" bool fn_0326ab30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
