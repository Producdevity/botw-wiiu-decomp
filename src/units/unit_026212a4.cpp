#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_0262071c(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_025c6c6c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100f90ec;

namespace {
struct SubobjectOwner {
    char unknown_0[0x2A4];
    char member;
};
} // namespace

extern "C" void fn_02620d90(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025c6c6c(object);
    registration.second = &data_10263910;
    registration.first = &data_100f90ec;
    fn_030e9be0(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" void fn_026210b8(void* a, void* b);

extern "C" bool fn_02621174(void* a, int* b) {
    if (*b == 3) {
        fn_026210b8(a, b);
        return true;
    }
    return false;
}

extern "C" bool fn_026215d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026215e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026215f0(void* p) { return false; }

extern "C" bool fn_026215f8(void* p) { return false; }

extern "C" bool fn_02621600(void* p) { return true; }

extern "C" bool fn_02621608(void* p) { return false; }

extern "C" bool fn_02621610(void* p) { return true; }

extern "C" int fn_02621628(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02621630(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02621650(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02621658(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02621664(void* p) { return true; }

extern "C" int fn_0262166c(void* p) { return 9; }

extern "C" bool fn_02621674(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c01c, data_1048c020, data_100f9020, Pointer,
                            data_1048b490, data_1048b494, data_100f9000, Pointer, data_10485ed8,
                            data_10486e88, data_100f8ff0, Pointer, data_10485ed0, data_10486d38,
                            data_100f8fe0);

extern "C" bool fn_02621680(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
