#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c30cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022c3120(void* p) { return true; }

extern "C" bool fn_022c3d78(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_022c3dbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c3dc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c3dd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c3de0(void* p) { return false; }

extern "C" bool fn_022c3de8(void* p) { return false; }

extern "C" bool fn_022c3df0(void* p) { return true; }

extern "C" bool fn_022c3dfc(void* p) { return false; }

extern "C" bool fn_022c3e04(void* p) { return false; }

extern "C" bool fn_022c3e0c(void* p) { return true; }

extern "C" void* fn_022c3e18(void*, void*) { return 0; }

extern "C" int fn_022c3e20(const void*) { return 0; }

extern "C" bool fn_022c3e28(void* p) { return true; }

extern "C" void* fn_022c3e30(const void*) { return 0; }

extern "C" bool fn_022c3e38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c3e4c(void*) {}

extern "C" void* fn_022c3e50(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c3fe8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489818, data_10489814, data_10074f04, Pointer,
                            data_10487130, data_10487158, data_10074ef4, Pointer, data_10485ed4,
                            data_10486d3c, data_10074ee4, Pointer, data_10485ed0, data_10486d38,
                            data_10074ed4);

extern "C" bool fn_022c3ff0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
