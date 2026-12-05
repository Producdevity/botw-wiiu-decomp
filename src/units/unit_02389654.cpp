#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0238917c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023893a8(void* p) { return true; }

extern "C" bool fn_0238987c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02389888(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02389894(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023898a0(void* p) { return false; }

extern "C" bool fn_023898a8(void* p) { return false; }

extern "C" bool fn_023898b8(void* p) { return false; }

extern "C" bool fn_023898c0(void* p) { return false; }

extern "C" bool fn_023898c8(void* p) { return true; }

extern "C" void* fn_023898d4(void*, void*) { return 0; }

extern "C" int fn_023898dc(const void*) { return 0; }

extern "C" bool fn_023898e4(void* p) { return true; }

extern "C" void* fn_023898ec(const void*) { return 0; }

extern "C" bool fn_023898f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02389908(void*) {}

extern "C" void* fn_0238990c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02389ac8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a338, data_1048a33c, data_10095e0c, Token,
                            data_10485ed4, data_10486d3c, data_10095dfc, Token, data_10485ed0,
                            data_10486d38, data_10095dec);

extern "C" bool fn_02389ad0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
