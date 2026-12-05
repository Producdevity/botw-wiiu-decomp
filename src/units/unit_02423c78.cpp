#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_02422e1c(void* p) { return *(unsigned*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02422f74(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02422fc8(void* p) { return true; }

extern "C" bool fn_02423cec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02423cf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02423d04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02423d10(void* p) { return false; }

extern "C" bool fn_02423d18(void* p) { return false; }

extern "C" bool fn_02423d20(void* p) { return true; }

extern "C" bool fn_02423d28(void* p) { return false; }

extern "C" bool fn_02423d30(void* p) { return false; }

extern "C" bool fn_02423d38(void* p) { return true; }

extern "C" void* fn_02423d44(void*, void*) { return 0; }

extern "C" int fn_02423d4c(const void*) { return 0; }

extern "C" bool fn_02423d54(void* p) { return true; }

extern "C" void* fn_02423d5c(const void*) { return 0; }

extern "C" bool fn_02423d64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02423d78(void*) {}

extern "C" void* fn_02423d7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02423d84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048abe0, data_1048abdc, data_100b0d04, Token,
                            data_10485ed4, data_10486d3c, data_100b0cf4, Token, data_10485ed0,
                            data_10486d38, data_100b0ce4);

extern "C" bool fn_02423d8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
