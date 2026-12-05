#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a4620(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021a4674(void* p) { return true; }

extern "C" void fn_021a4838(int a0) {}

extern "C" void fn_021a483c(int a0) {}

extern "C" bool fn_021a4c14(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021a4c58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a4c64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a4c70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a4c7c(void* p) { return false; }

extern "C" bool fn_021a4c84(void* p) { return false; }

extern "C" bool fn_021a4c8c(void* p) { return true; }

extern "C" bool fn_021a4c94(void* p) { return false; }

extern "C" bool fn_021a4c9c(void* p) { return false; }

extern "C" bool fn_021a4ca4(void* p) { return true; }

extern "C" void* fn_021a4cb0(void*, void*) { return 0; }

extern "C" int fn_021a4cb8(const void*) { return 0; }

extern "C" bool fn_021a4cc0(void* p) { return true; }

extern "C" void* fn_021a4cc8(const void*) { return 0; }

extern "C" bool fn_021a4cd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a4ce4(void*) {}

extern "C" void* fn_021a4ce8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a5030(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048838c, data_10488390, data_1003e0ec, Token,
                            data_10485ed4, data_10486d3c, data_1003e0dc, Token, data_10485ed0,
                            data_10486d38, data_1003e0cc);

extern "C" bool fn_021a5038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
