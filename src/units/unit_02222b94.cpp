#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02222250(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0221d998, 0, 0>(object, release_flags);
}

extern "C" bool fn_02222c08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02222c14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02222c20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02222c2c(void* p) { return false; }

extern "C" bool fn_02222c34(void* p) { return false; }

extern "C" bool fn_02222c3c(void* p) { return true; }

extern "C" bool fn_02222c44(void* p) { return false; }

extern "C" bool fn_02222c4c(void* p) { return false; }

extern "C" bool fn_02222c54(void* p) { return true; }

extern "C" void* fn_02222c60(void*, void*) { return 0; }

extern "C" int fn_02222c68(const void*) { return 0; }

extern "C" bool fn_02222c70(void* p) { return true; }

extern "C" void* fn_02222c78(const void*) { return 0; }

extern "C" bool fn_02222c80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02222c94(void*) {}

extern "C" void* fn_02222c98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02222ca0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488df0, data_10488dec, data_10059db8, Pointer,
                            data_10487c80, data_10487c84, data_10059da8, Pointer, data_10485ed4,
                            data_10486d3c, data_10059d98, Pointer, data_10485ed0, data_10486d38,
                            data_10059d88);

extern "C" bool fn_02222ca8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
