#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e9364(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023e93b8(void* p) { return true; }

extern "C" bool fn_023e9f14(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023e9f58(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023e9f9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e9fa8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023e9fb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e9fc0(void* p) { return false; }

extern "C" bool fn_023e9fc8(void* p) { return false; }

extern "C" bool fn_023e9fd0(void* p) { return true; }

extern "C" bool fn_023e9fd8(void* p) { return false; }

extern "C" bool fn_023e9fe0(void* p) { return false; }

extern "C" bool fn_023e9fe8(void* p) { return true; }

extern "C" void* fn_023e9ff4(void*, void*) { return 0; }

extern "C" int fn_023e9ffc(const void*) { return 0; }

extern "C" bool fn_023ea004(void* p) { return true; }

extern "C" void* fn_023ea00c(const void*) { return 0; }

extern "C" bool fn_023ea014(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ea028(void*) {}

extern "C" void* fn_023ea02c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ea354(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a84c, data_1048a848, data_100a6d88, Token,
                            data_10485ed4, data_10486d3c, data_100a6d78, Token, data_10485ed0,
                            data_10486d38, data_100a6d68);

extern "C" bool fn_023ea35c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
