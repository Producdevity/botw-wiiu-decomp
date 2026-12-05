#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023c6a2c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_023c6a80() { return 1; }

extern "C" bool fn_023c8248(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023c828c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023c8298(void* p) { return false; }

extern "C" bool fn_023c82a0(void* p) { return false; }

extern "C" bool fn_023c82a8(void* p) { return true; }

extern "C" bool fn_023c82b0(void* p) { return false; }

extern "C" bool fn_023c82b8(void* p) { return false; }

extern "C" bool fn_023c82c0(void* p) { return true; }

extern "C" void* fn_023c82cc(void*, void*) { return 0; }

extern "C" int fn_023c82d4(const void*) { return 0; }

extern "C" bool fn_023c82dc(void* p) { return true; }

extern "C" void* fn_023c82e4(const void*) { return 0; }

extern "C" bool fn_023c82ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c8300(void*) {}

extern "C" void* fn_023c8304(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c849c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a704, data_1048a708, data_100a1ae8, Token,
                            data_10485ed4, data_10486d3c, data_100a1ad8, Token, data_10485ed0,
                            data_10486d38, data_100a1ac8);

extern "C" bool fn_023c84a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
