#include "botw/virtual_callback_forwarding.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020c0c08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c0c14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c0c20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c0c2c(void* p) { return false; }

extern "C" bool fn_020c0c34(void* p) { return false; }

extern "C" bool fn_020c0c3c(void* p) { return true; }

extern "C" bool fn_020c0c44(void* p) { return false; }

extern "C" bool fn_020c0c4c(void* p) { return false; }

extern "C" bool fn_020c0c54(void* p) { return true; }

extern "C" void* fn_020c0c60(void*, void*) { return 0; }

extern "C" int fn_020c0c68(const void*) { return 0; }

extern "C" bool fn_020c0c70(void* p) { return true; }

extern "C" void* fn_020c0c78(const void*) { return 0; }

extern "C" bool fn_020c0c80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c0c94(void*) {}

extern "C" void* fn_020c0c98(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c0e50(void*, const void*) { return true; }

extern "C" void* fn_020c0e58(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_020c0e60(void* object, unsigned flags) { destroy(object, flags); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487390, data_1048738c, data_10016aa4, Pointer,
                            data_10487388, data_10487384, data_10016a54, Pointer, data_10487130,
                            data_10487158, data_10016a44, Token, data_10485ed4, data_10486d3c,
                            data_10016a34, Token, data_10485ed0, data_10486d38, data_10016a24);

extern "C" bool fn_020c0eb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
