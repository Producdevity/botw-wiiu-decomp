#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_034fda60(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_034fdb5c(void* p) { return true; }

extern "C" bool fn_034fe2e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_034fe328(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_034fe334(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_034fe340(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_034fe34c(void* p) { return false; }

extern "C" bool fn_034fe354(void* p) { return false; }

extern "C" bool fn_034fe364(void* p) { return false; }

extern "C" bool fn_034fe36c(void* p) { return false; }

extern "C" bool fn_034fe374(void* p) { return true; }

extern "C" void* fn_034fe380(void*, void*) { return 0; }

extern "C" int fn_034fe388(const void*) { return 0; }

extern "C" bool fn_034fe390(void* p) { return true; }

extern "C" void* fn_034fe398(const void*) { return 0; }

extern "C" bool fn_034fe3a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_034fe3b4(void*) {}

extern "C" void* fn_034fe3b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_034fe704(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fce8, data_10493fdc, data_102d10b8, Token,
                            data_10485ed4, data_10486d3c, data_102d10a8, Token, data_10485ed0,
                            data_10486d38, data_102d1098);

extern "C" bool fn_034fe70c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
