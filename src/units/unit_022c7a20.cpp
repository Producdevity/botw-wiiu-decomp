#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022c5eb8(void* object, unsigned flags);

extern "C" void fn_022c7710(void* object, unsigned flags) {
    teardown::destroy<fn_022c5eb8, 0, 0>(object, flags);
}

extern "C" bool fn_022c7a74(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022c7ab8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c7ac4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c7ad0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c7adc(void* p) { return false; }

extern "C" bool fn_022c7ae4(void* p) { return false; }

extern "C" bool fn_022c7aec(void* p) { return true; }

extern "C" bool fn_022c7af4(void* p) { return false; }

extern "C" bool fn_022c7afc(void* p) { return false; }

extern "C" bool fn_022c7b04(void* p) { return true; }

extern "C" void* fn_022c7b10(void*, void*) { return 0; }

extern "C" int fn_022c7b18(const void*) { return 0; }

extern "C" bool fn_022c7b20(void* p) { return true; }

extern "C" void* fn_022c7b28(const void*) { return 0; }

extern "C" bool fn_022c7b30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c7b44(void*) {}

extern "C" void* fn_022c7b48(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c7ce0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489850, data_10489854, data_10075b78, Pointer,
                            data_10489844, data_10489840, data_10075b68, Pointer, data_10485ed4,
                            data_10486d3c, data_10075b58, Pointer, data_10485ed0, data_10486d38,
                            data_10075b48);

extern "C" bool fn_022c7ce8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
