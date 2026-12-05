#include "botw/runtime_type_chain.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_032c955c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdd4, data_10492ce4, data_102a8034, Token,
                            data_10485ed4, data_10486d3c, data_102a8004, Token, data_10485ed0,
                            data_10486d38, data_102a7ff4);

extern "C" bool fn_032c9cd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_032c9e88(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c9e94(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c9ea0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c9eac(void* p) { return false; }

extern "C" bool fn_032c9eb4(void* p) { return false; }

extern "C" bool fn_032c9ebc(void* p) { return true; }

extern "C" bool fn_032c9ec4(void* p) { return false; }

extern "C" bool fn_032c9ecc(void* p) { return false; }

extern "C" bool fn_032c9ed4(void* p) { return true; }

extern "C" void* fn_032c9ee0(void*, void*) { return 0; }

extern "C" int fn_032c9ee8(const void*) { return 0; }

extern "C" bool fn_032c9ef0(void* p) { return true; }

extern "C" void* fn_032c9ef8(const void*) { return 0; }

extern "C" bool fn_032c9f00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c9f14(void*) {}

extern "C" void* fn_032c9f18(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c9f20(void*, const void*) { return true; }
