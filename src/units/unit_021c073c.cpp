#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c02b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021c0394(void* p) { return true; }

extern "C" bool fn_021c0964(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c09a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c09b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c09c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c09cc(void* p) { return false; }

extern "C" bool fn_021c09d4(void* p) { return false; }

extern "C" bool fn_021c09e4(void* p) { return false; }

extern "C" bool fn_021c09ec(void* p) { return false; }

extern "C" bool fn_021c09f4(void* p) { return true; }

extern "C" void* fn_021c0a00(void*, void*) { return 0; }

extern "C" int fn_021c0a08(const void*) { return 0; }

extern "C" bool fn_021c0a10(void* p) { return true; }

extern "C" void* fn_021c0a18(const void*) { return 0; }

extern "C" bool fn_021c0a20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c0a34(void*) {}

extern "C" void* fn_021c0a38(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c0d84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488548, data_1048854c, data_10042fc0, Token,
                            data_10485ed4, data_10486d3c, data_10042fb0, Token, data_10485ed0,
                            data_10486d38, data_10042fa0);

extern "C" bool fn_021c0d8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
