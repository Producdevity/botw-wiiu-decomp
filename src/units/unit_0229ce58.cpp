#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0229caa4(void* p) { return false; }

extern "C" void* fn_0229caac(void* p) { return (char*)p + 16; }

extern "C" void fn_02296800(void* object, unsigned flags);

extern "C" void fn_0229cb74(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02296800, 0, 0>(object, release_flags);
}

extern "C" bool fn_0229ceac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0229cef0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229cefc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229cf08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229cf14(void* p) { return false; }

extern "C" bool fn_0229cf1c(void* p) { return false; }

extern "C" bool fn_0229cf24(void* p) { return true; }

extern "C" bool fn_0229cf2c(void* p) { return false; }

extern "C" bool fn_0229cf34(void* p) { return false; }

extern "C" bool fn_0229cf3c(void* p) { return true; }

extern "C" void* fn_0229cf48(void*, void*) { return 0; }

extern "C" int fn_0229cf50(const void*) { return 0; }

extern "C" bool fn_0229cf58(void* p) { return true; }

extern "C" void* fn_0229cf60(const void*) { return 0; }

extern "C" bool fn_0229cf68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229cf7c(void*) {}

extern "C" void* fn_0229cf80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229d118(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489560, data_10489564, data_1006f610, Pointer,
                            data_104894e0, data_104894e4, data_1006f600, Pointer, data_10485ed4,
                            data_10486d3c, data_1006f5f0, Pointer, data_10485ed0, data_10486d38,
                            data_1006f5e0);

extern "C" bool fn_0229d120(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
