#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f2510(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021f2564(void* p) { return true; }

extern "C" bool fn_021f2ec8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_021f2f0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f2f18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f2f24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f2f30(void* p) { return false; }

extern "C" bool fn_021f2f38(void* p) { return false; }

extern "C" bool fn_021f2f40(void* p) { return true; }

extern "C" bool fn_021f2f48(void* p) { return false; }

extern "C" bool fn_021f2f50(void* p) { return false; }

extern "C" bool fn_021f2f58(void* p) { return true; }

extern "C" void* fn_021f2f64(void*, void*) { return 0; }

extern "C" int fn_021f2f6c(const void*) { return 0; }

extern "C" bool fn_021f2f74(void* p) { return true; }

extern "C" void* fn_021f2f7c(const void*) { return 0; }

extern "C" bool fn_021f2f84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f2f98(void*) {}

extern "C" void* fn_021f2f9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f3134(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048895c, data_10488958, data_1004e800, Token,
                            data_10485ed4, data_10486d3c, data_1004e7f0, Token, data_10485ed0,
                            data_10486d38, data_1004e7e0);

extern "C" bool fn_021f313c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
