#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02218648(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0221869c(void* p) { return true; }

extern "C" void fn_022186a4(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_02218c4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02218c58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02218c64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02218c70(void* p) { return false; }

extern "C" bool fn_02218c78(void* p) { return false; }

extern "C" bool fn_02218c80(void* p) { return true; }

extern "C" bool fn_02218c88(void* p) { return false; }

extern "C" bool fn_02218c90(void* p) { return false; }

extern "C" bool fn_02218c98(void* p) { return true; }

extern "C" void* fn_02218ca4(void*, void*) { return 0; }

extern "C" int fn_02218cac(const void*) { return 0; }

extern "C" bool fn_02218cb4(void* p) { return true; }

extern "C" void* fn_02218cbc(const void*) { return 0; }

extern "C" bool fn_02218cc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02218cd8(void*) {}

extern "C" void* fn_02218cdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02218ce4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488cb0, data_10488cb4, data_10057520, Token,
                            data_10485ed4, data_10486d3c, data_10057510, Token, data_10485ed0,
                            data_10486d38, data_10057500);

extern "C" bool fn_02218cec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
