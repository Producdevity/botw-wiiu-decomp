#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" bool fn_021f5064(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f5070(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f507c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f5088(void* p) { return false; }

extern "C" bool fn_021f5090(void* p) { return false; }

extern "C" bool fn_021f5098(void* p) { return true; }

extern "C" bool fn_021f50a0(void* p) { return false; }

extern "C" bool fn_021f50a8(void* p) { return false; }

extern "C" bool fn_021f50b0(void* p) { return true; }

extern "C" void* fn_021f50bc(void*, void*) { return 0; }

extern "C" int fn_021f50c4(const void*) { return 0; }

extern "C" bool fn_021f50cc(void* p) { return true; }

extern "C" void* fn_021f50d4(const void*) { return 0; }

extern "C" bool fn_021f50dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f50f0(void*) {}

extern "C" void* fn_021f50f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f50fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_1004ebe8, Pointer,
                               data_10487b50, data_10488778, data_1004ebb8, Pointer, data_10485ecc,
                               data_10487120, data_1004eb68);

extern "C" bool fn_021f517c(const void*, const RuntimeTag* other) {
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

extern "C" void fn_021f5238(void* object, unsigned flags) { destroy(object, flags); }
