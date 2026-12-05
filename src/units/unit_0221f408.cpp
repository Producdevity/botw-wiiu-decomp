#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221efc0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0221f014(void* p) { return true; }

extern "C" void fn_0221f01c(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_0221f630(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0221f674(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221f680(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221f68c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221f698(void* p) { return false; }

extern "C" bool fn_0221f6a0(void* p) { return false; }

extern "C" bool fn_0221f6a8(void* p) { return true; }

extern "C" bool fn_0221f6b0(void* p) { return false; }

extern "C" bool fn_0221f6b8(void* p) { return false; }

extern "C" bool fn_0221f6c0(void* p) { return true; }

extern "C" void* fn_0221f6cc(void*, void*) { return 0; }

extern "C" int fn_0221f6d4(const void*) { return 0; }

extern "C" bool fn_0221f6dc(void* p) { return true; }

extern "C" void* fn_0221f6e4(const void*) { return 0; }

extern "C" bool fn_0221f6ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221f700(void*) {}

extern "C" void* fn_0221f704(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221f89c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488dbc, data_10488dc0, data_10059458, Token,
                            data_10485ed4, data_10486d3c, data_10059448, Token, data_10485ed0,
                            data_10486d38, data_10059438);

extern "C" bool fn_0221f8a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
