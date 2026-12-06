#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0281b7a8(void* object, unsigned flags);

extern "C" void fn_02811584(void* object, unsigned flags) {
    teardown::destroy<fn_0281b7a8, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0281bfc0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1013c934;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x50];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02811ba0(void* object) {
    Registration registration;

    fn_0281bfc0(object);
    registration.second = &data_10263910;
    registration.first = &data_1013c934;
    fn_030e9be0(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02812050(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028121c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028121d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028121dc(void* p) { return false; }

extern "C" bool fn_028121e4(void* p) { return false; }

extern "C" bool fn_028121ec(void* p) { return true; }

extern "C" bool fn_028121f4(void* p) { return false; }

extern "C" bool fn_028121fc(void* p) { return false; }

extern "C" bool fn_02812204(void* p) { return true; }

extern "C" int fn_02812368(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02812370(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02812390(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02812398(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028123a4(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d308, data_1048d30c, data_1013c8f0, Pointer,
                            data_1048d2f8, data_1048d2fc, data_1013c8d0, Pointer, data_10485ed8,
                            data_10486e88, data_1013c8c0, Pointer, data_10485ed0, data_10486d38,
                            data_1013c8b0);

extern "C" bool fn_028123b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
