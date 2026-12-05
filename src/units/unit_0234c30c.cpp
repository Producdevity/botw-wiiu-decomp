#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0234bb3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0234bb90(void* p) { return true; }

extern "C" void fn_0234bb98(void* object) {
    *(unsigned char*)((char*)object + 37) = 0;
    *(unsigned char*)((char*)object + 36) = 0;
}

extern "C" void fn_0234c534(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0234c6f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0234c734(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234c740(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234c74c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234c758(void* p) { return false; }

extern "C" bool fn_0234c760(void* p) { return false; }

extern "C" bool fn_0234c768(void* p) { return true; }

extern "C" bool fn_0234c770(void* p) { return false; }

extern "C" bool fn_0234c778(void* p) { return false; }

extern "C" bool fn_0234c780(void* p) { return true; }

extern "C" void* fn_0234c78c(void*, void*) { return 0; }

extern "C" int fn_0234c794(const void*) { return 0; }

extern "C" bool fn_0234c79c(void* p) { return true; }

extern "C" void* fn_0234c7a4(const void*) { return 0; }

extern "C" bool fn_0234c7ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234c7c0(void*) {}

extern "C" void* fn_0234c7c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234cb0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fec, data_10489ff0, data_1008bf10, Token,
                            data_10485ed4, data_10486d3c, data_1008bf00, Token, data_10485ed0,
                            data_10486d38, data_1008bef0);

extern "C" bool fn_0234cb14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
