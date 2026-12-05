#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023d6b38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023d6b8c(void* p) { return true; }

extern "C" bool fn_023d7d9c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023d7de0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d7dec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023d7df8(void* p) { return false; }

extern "C" bool fn_023d7e00(void* p) { return false; }

extern "C" bool fn_023d7e08(void* p) { return true; }

extern "C" bool fn_023d7e10(void* p) { return false; }

extern "C" bool fn_023d7e18(void* p) { return false; }

extern "C" bool fn_023d7e20(void* p) { return true; }

extern "C" void* fn_023d7e2c(void*, void*) { return 0; }

extern "C" int fn_023d7e34(const void*) { return 0; }

extern "C" bool fn_023d7e3c(void* p) { return true; }

extern "C" void* fn_023d7e44(const void*) { return 0; }

extern "C" bool fn_023d7e4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d7e60(void*) {}

extern "C" void* fn_023d7e64(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d7ffc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a794, data_1048a790, data_100a3b30, Token,
                            data_10485ed4, data_10486d3c, data_100a3b20, Token, data_10485ed0,
                            data_10486d38, data_100a3b10);

extern "C" bool fn_023d8004(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
