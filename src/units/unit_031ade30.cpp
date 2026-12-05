#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_031ac3dc(void* p) { return true; }

extern "C" void fn_031ae6b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_031ae6cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_031ae6e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_031ae724(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_031ae768(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_031ae774(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_031ae780(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_031ae78c(void* p) { return false; }

extern "C" bool fn_031ae794(void* p) { return false; }

extern "C" bool fn_031ae79c(void* p) { return true; }

extern "C" bool fn_031ae7a4(void* p) { return false; }

extern "C" bool fn_031ae7ac(void* p) { return false; }

extern "C" bool fn_031ae7b4(void* p) { return true; }

extern "C" void* fn_031ae7c0(void*, void*) { return 0; }

extern "C" int fn_031ae7c8(const void*) { return 0; }

extern "C" bool fn_031ae7d0(void* p) { return true; }

extern "C" void* fn_031ae7d8(const void*) { return 0; }

extern "C" bool fn_031ae7e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_031ae7f4(void*) {}

extern "C" void* fn_031ae7f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_031aecd0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd18, data_10492810, data_1028ddd8, Token,
                            data_10485ed4, data_10486d3c, data_1028dd60, Token, data_10485ed0,
                            data_10486d38, data_1028dd50);

extern "C" bool fn_031aecd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
