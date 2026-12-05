#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023855c8(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023856b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0238570c(void* p) { return true; }

extern "C" bool fn_02386018(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02386024(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02386030(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0238603c(void* p) { return false; }

extern "C" bool fn_02386044(void* p) { return false; }

extern "C" bool fn_0238604c(void* p) { return true; }

extern "C" bool fn_02386054(void* p) { return false; }

extern "C" bool fn_0238605c(void* p) { return false; }

extern "C" bool fn_02386064(void* p) { return true; }

extern "C" void* fn_02386070(void*, void*) { return 0; }

extern "C" int fn_02386078(const void*) { return 0; }

extern "C" bool fn_02386080(void* p) { return true; }

extern "C" void* fn_02386088(const void*) { return 0; }

extern "C" bool fn_02386090(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023860a4(void*) {}

extern "C" void* fn_023860a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023860b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2e8, data_1048a2ec, data_10095018, Token,
                            data_10485ed4, data_10486d3c, data_10095008, Token, data_10485ed0,
                            data_10486d38, data_10094ff8);

extern "C" bool fn_023860b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
