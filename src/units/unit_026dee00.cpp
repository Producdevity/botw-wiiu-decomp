#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x3C), 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_026de364(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_026dee54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026dee60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026dee6c(void* p) { return false; }

extern "C" bool fn_026dee74(void* p) { return false; }

extern "C" bool fn_026dee7c(void* p) { return true; }

extern "C" bool fn_026dee84(void* p) { return false; }

extern "C" bool fn_026dee8c(void* p) { return false; }

extern "C" bool fn_026dee94(void* p) { return true; }

extern "C" int fn_026deeac(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026deeb4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026deed4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026deedc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c764, data_1048c760, data_10115ce0, Token,
                            data_10485ed8, data_10486e88, data_10115cd0, Token, data_10485ed0,
                            data_10486d38, data_10115cc0);

extern "C" bool fn_026deee8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
