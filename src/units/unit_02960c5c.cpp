#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_0296090c(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x5C), 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_029609dc(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02960cb0(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02960cbc(void* p) { return false; }

extern "C" bool fn_02960cc4(void* p) { return false; }

extern "C" bool fn_02960ccc(void* p) { return true; }

extern "C" bool fn_02960cd4(void* p) { return false; }

extern "C" bool fn_02960cdc(void* p) { return false; }

extern "C" bool fn_02960ce4(void* p) { return true; }

extern "C" int fn_02960cfc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02960d04(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02960d24(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02960d2c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02960d38(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_02960e1c(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048e160, data_1048e164, data_1016e5e0, Pointer,
                            data_1048e050, data_1048e054, data_1016e5d0, Pointer, data_1048c4fc,
                            data_1048c500, data_1016e5c0, Token, data_10485ed8, data_10486e88,
                            data_1016e5b0, Token, data_10485ed0, data_10486d38, data_1016e5a0);

extern "C" bool fn_02960e28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
