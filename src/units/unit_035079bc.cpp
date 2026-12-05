#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03506e68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03507710(void* p) { return true; }

extern "C" bool fn_03507a3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03507a48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03507a54(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03507a60(void* p) { return false; }

extern "C" bool fn_03507a68(void* p) { return false; }

extern "C" bool fn_03507a78(void* p) { return false; }

extern "C" bool fn_03507a80(void* p) { return false; }

extern "C" bool fn_03507a88(void* p) { return true; }

extern "C" void* fn_03507a94(void*, void*) { return 0; }

extern "C" int fn_03507a9c(const void*) { return 0; }

extern "C" bool fn_03507aa4(void* p) { return true; }

extern "C" void* fn_03507aac(const void*) { return 0; }

extern "C" bool fn_03507ab4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03507ac8(void*) {}

extern "C" void* fn_03507acc(const void*, unsigned int) { return 0; }

extern "C" bool fn_03507c88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104900ec, data_1049407c, data_102d2aa8, Token,
                            data_10485ed4, data_10486d3c, data_102d2a98, Token, data_10485ed0,
                            data_10486d38, data_102d2a88);

extern "C" bool fn_03507c90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
