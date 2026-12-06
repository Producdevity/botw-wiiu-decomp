#include "botw/lookup_copy.h"
#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_027fea3c(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1013ce18;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x24];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_028145a8(void* object) {
    Registration registration;

    fn_027fea3c(object);
    registration.second = &data_10263910;
    registration.first = &data_1013ce18;
    fn_030ea284(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02814698(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0281480c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02814818(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02814824(void* p) { return false; }

extern "C" bool fn_0281482c(void* p) { return false; }

extern "C" bool fn_02814834(void* p) { return true; }

extern "C" bool fn_0281483c(void* p) { return false; }

extern "C" bool fn_02814844(void* p) { return true; }

extern "C" int fn_028149a8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028149b0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028149d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028149d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_028149e8(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x14);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_028149f0(void* object, unsigned flags) { destroy(object, flags); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d31c, data_1048d318, data_1013cdb4, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013cd44, Pointer, data_10485ed8,
                            data_10486e88, data_1013cd34, Pointer, data_10485ed0, data_10486d38,
                            data_1013cd24);

extern "C" bool fn_02814a40(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
