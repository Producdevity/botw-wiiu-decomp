#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02129508(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0212955c(void* p) { return true; }

extern "C" bool fn_0212b218(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0212b25c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0212b2a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0212b2e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0212b328(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0212b334(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0212b340(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0212b34c(void* p) { return false; }

extern "C" bool fn_0212b354(void* p) { return false; }

extern "C" bool fn_0212b35c(void* p) { return true; }

extern "C" bool fn_0212b364(void* p) { return false; }

extern "C" bool fn_0212b36c(void* p) { return false; }

extern "C" bool fn_0212b374(void* p) { return true; }

extern "C" void* fn_0212b380(void*, void*) { return 0; }

extern "C" int fn_0212b388(const void*) { return 0; }

extern "C" bool fn_0212b390(void* p) { return true; }

extern "C" void* fn_0212b398(const void*) { return 0; }

extern "C" bool fn_0212b3a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0212b3b4(void*) {}

extern "C" void* fn_0212b3b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0212ba00(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ad8, data_10487ad4, data_10027f24, Token,
                            data_10485ed4, data_10486d3c, data_10027f14, Token, data_10485ed0,
                            data_10486d38, data_10027f04);

extern "C" bool fn_0212ba08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
