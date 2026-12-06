#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026749c0(void*, const void*);

extern "C" unsigned char data_101065a8[];

extern "C" void* fn_0267536c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_026749c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101065a8;
    return storage;
}

extern "C" void fn_02674a24(void* object, unsigned flags);

extern "C" void fn_026753d0(void* object, unsigned flags) {
    teardown::destroy<fn_02674a24, 0, 0>(object, flags);
}

extern "C" void fn_02674a80(void* object);

extern "C" void fn_030ea2e0(void* object);

extern "C" void fn_02675428(void* object) {
    __schedule_barrier();
    fn_02674a80(object);
    fn_030ea2e0(object);
}

extern "C" bool fn_02675690(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0267569c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026756a8(void*) { return false; }

extern "C" bool fn_026756b0(void*) { return false; }

extern "C" bool fn_026756b8(void* p) { return true; }

extern "C" bool fn_026756c0(void* p) { return false; }

extern "C" bool fn_026756c8(void* p) { return false; }

extern "C" bool fn_026756d0(void*) { return true; }

extern "C" void fn_026756d8(void*) {}

extern "C" int fn_026756e8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026756f0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02675710(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02675718(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c344, data_1048c348, data_10106584, Pointer,
                            data_1048c33c, data_1048c340, data_10106574, Pointer, data_10485ed8,
                            data_10486e88, data_10106564, Pointer, data_10485ed0, data_10486d38,
                            data_10106554);

extern "C" bool fn_02675724(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
