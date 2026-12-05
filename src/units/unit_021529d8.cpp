#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02152564(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021525b8(void* p) { return true; }

extern "C" bool fn_02152c00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02152c44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02152c50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02152c5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02152c68(void* p) { return false; }

extern "C" bool fn_02152c70(void* p) { return false; }

extern "C" bool fn_02152c78(void* p) { return true; }

extern "C" bool fn_02152c80(void* p) { return false; }

extern "C" bool fn_02152c88(void* p) { return false; }

extern "C" bool fn_02152c90(void* p) { return true; }

extern "C" void* fn_02152c9c(void*, void*) { return 0; }

extern "C" int fn_02152ca4(const void*) { return 0; }

extern "C" bool fn_02152cac(void* p) { return true; }

extern "C" void* fn_02152cb4(const void*) { return 0; }

extern "C" bool fn_02152cbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02152cd0(void*) {}

extern "C" void* fn_02152cd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215301c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487de0, data_10487de4, data_1002f44c, Token,
                            data_10485ed4, data_10486d3c, data_1002f43c, Token, data_10485ed0,
                            data_10486d38, data_1002f42c);

extern "C" bool fn_02153024(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
