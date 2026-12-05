#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02296800(void* object, unsigned flags);

extern "C" void fn_02295888(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02296800, 0, 0>(object, release_flags);
}

extern "C" bool fn_02295d84(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02295dc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02295dd4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02295de0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02295dec(void* p) { return false; }

extern "C" bool fn_02295df4(void* p) { return false; }

extern "C" bool fn_02295dfc(void* p) { return true; }

extern "C" bool fn_02295e04(void* p) { return false; }

extern "C" bool fn_02295e0c(void* p) { return false; }

extern "C" bool fn_02295e14(void* p) { return true; }

extern "C" void* fn_02295e20(void*, void*) { return 0; }

extern "C" int fn_02295e28(const void*) { return 0; }

extern "C" bool fn_02295e30(void* p) { return true; }

extern "C" void* fn_02295e38(const void*) { return 0; }

extern "C" bool fn_02295e40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02295e54(void*) {}

extern "C" void* fn_02295e58(const void*, unsigned int) { return 0; }

extern "C" bool fn_02295ff0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489510, data_10489514, data_1006d6c8, Pointer,
                            data_104894e0, data_104894e4, data_1006d6b8, Pointer, data_10485ed4,
                            data_10486d3c, data_1006d6a8, Pointer, data_10485ed0, data_10486d38,
                            data_1006d698);

extern "C" bool fn_02295ff8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
