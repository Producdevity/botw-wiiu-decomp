#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023c1a68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023c1b5c(void* p) { return true; }

extern "C" bool fn_023c24a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023c24e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023c24f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023c24fc(void* p) { return false; }

extern "C" bool fn_023c2504(void* p) { return false; }

extern "C" bool fn_023c250c(void* p) { return true; }

extern "C" bool fn_023c2514(void* p) { return false; }

extern "C" bool fn_023c251c(void* p) { return false; }

extern "C" bool fn_023c2524(void* p) { return true; }

extern "C" void* fn_023c2530(void*, void*) { return 0; }

extern "C" int fn_023c2538(const void*) { return 0; }

extern "C" bool fn_023c2540(void* p) { return true; }

extern "C" void* fn_023c2548(const void*) { return 0; }

extern "C" bool fn_023c2550(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c2564(void*) {}

extern "C" void* fn_023c2568(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c2700(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a6e4, data_1048a6e8, data_100a0ec8, Token,
                            data_10485ed4, data_10486d3c, data_100a0eb8, Token, data_10485ed0,
                            data_10486d38, data_100a0ea8);

extern "C" bool fn_023c2708(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
