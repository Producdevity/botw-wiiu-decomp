#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020d56a4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020d56f8(void*, void*) { return true; }

extern "C" void fn_020d5870(void*) {}

extern "C" bool fn_020d5c28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_020d5c6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d5c78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020d5c84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d5c90(void*) { return false; }

extern "C" bool fn_020d5c98(void*) { return false; }

extern "C" bool fn_020d5ca0(void* p) { return true; }

extern "C" bool fn_020d5ca8(void* p) { return false; }

extern "C" bool fn_020d5cb0(void* p) { return false; }

extern "C" bool fn_020d5cb8(void*) { return true; }

extern "C" void fn_020d5cc0(void*) {}

extern "C" void* fn_020d5cc4(void*, void*) { return 0; }

extern "C" int fn_020d5ccc(const void*) { return 0; }

extern "C" bool fn_020d5cd4(void*, void*, void*) { return true; }

extern "C" void* fn_020d5cdc(const void*) { return 0; }

extern "C" bool fn_020d5ce4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d5cf8(void*) {}

extern "C" void* fn_020d5cfc(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d5e94(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875d0, data_104875d4, data_1001a748, Token,
                            data_10485ed4, data_10486d3c, data_1001a738, Token, data_10485ed0,
                            data_10486d38, data_1001a728);

extern "C" bool fn_020d5e9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
