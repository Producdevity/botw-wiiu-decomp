#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const float data_10549df4[];

extern "C" void fn_0261926c(void* p, float* q) {
    q[0] = data_10549df4[0];
    q[1] = data_10549df4[1];
    q[2] = data_10549df4[2];
}

extern "C" void fn_0261681c(void* object, unsigned flags);

extern "C" void fn_02619318(void* object, unsigned flags) {
    teardown::destroy<fn_0261681c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02618190(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100f7e00;

namespace {
struct SubobjectOwner {
    char unknown_0[0x44];
    char member;
};
} // namespace

extern "C" void fn_026197f0(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02618190(object);
    registration.second = &data_10263910;
    registration.first = &data_100f7e00;
    fn_030e9b44(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02619898(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026198a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026198b0(void* p) { return false; }

extern "C" bool fn_026198b8(void* p) { return false; }

extern "C" bool fn_026198c0(void* p) { return true; }

extern "C" bool fn_026198c8(void* p) { return false; }

extern "C" bool fn_026198d0(void* p) { return false; }

extern "C" bool fn_026198d8(void* p) { return true; }

extern "C" int fn_026198f0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026198f8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02619918(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02619920(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bfbc, data_1048bfc0, data_100f7de4, Pointer,
                            data_1048bfac, data_1048bfb0, data_100f7dd4, Pointer, data_10485ed8,
                            data_10486e88, data_100f7dc4, Pointer, data_10485ed0, data_10486d38,
                            data_100f7db4);

extern "C" bool fn_0261992c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
