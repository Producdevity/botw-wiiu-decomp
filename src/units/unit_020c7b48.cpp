#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_020c7214(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" bool fn_020c721c(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020c72fc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020c7350(void* p) { return true; }

extern "C" bool fn_020c7b9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c7ba8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c7bb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c7bc0(void* p) { return false; }

extern "C" bool fn_020c7bc8(void* p) { return false; }

extern "C" bool fn_020c7bd0(void* p) { return true; }

extern "C" bool fn_020c7bd8(void* p) { return false; }

extern "C" bool fn_020c7be0(void* p) { return false; }

extern "C" bool fn_020c7be8(void* p) { return true; }

extern "C" void* fn_020c7bf4(void*, void*) { return 0; }

extern "C" int fn_020c7bfc(const void*) { return 0; }

extern "C" bool fn_020c7c04(void* p) { return true; }

extern "C" void* fn_020c7c0c(const void*) { return 0; }

extern "C" bool fn_020c7c14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c7c28(void*) {}

extern "C" void* fn_020c7c2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c7c34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104874a8, data_104874ac, data_10017d78, Token,
                            data_10485ed4, data_10486d3c, data_10017d68, Token, data_10485ed0,
                            data_10486d38, data_10017d58);

extern "C" bool fn_020c7c3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
