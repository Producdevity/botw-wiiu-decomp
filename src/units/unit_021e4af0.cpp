#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" bool fn_021e4b44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e4b50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e4b5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e4b68(void* p) { return false; }

extern "C" bool fn_021e4b70(void* p) { return false; }

extern "C" bool fn_021e4b78(void* p) { return true; }

extern "C" bool fn_021e4b80(void* p) { return false; }

extern "C" bool fn_021e4b88(void* p) { return false; }

extern "C" bool fn_021e4b90(void* p) { return true; }

extern "C" void* fn_021e4b9c(void*, void*) { return 0; }

extern "C" int fn_021e4ba4(const void*) { return 0; }

extern "C" bool fn_021e4bac(void* p) { return true; }

extern "C" void* fn_021e4bb4(const void*) { return 0; }

extern "C" bool fn_021e4bbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e4bd0(void*) {}

extern "C" void* fn_021e4bd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e4bdc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_1004b430, Pointer,
                               data_10487b50, data_10488778, data_1004b400, Pointer, data_10485ecc,
                               data_10487120, data_1004b3b0);

extern "C" bool fn_021e4c5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x1C), 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_021e4d18(void* object, unsigned flags) { destroy(object, flags); }
