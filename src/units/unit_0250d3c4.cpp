#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

typedef int s32;

extern "C" void fn_024bdc70(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100d35e8;

namespace {
struct SubobjectOwner {
    char unknown_0[0xF4];
    char member;
};
} // namespace

extern "C" void fn_0250d370(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_024bdc70(object);
    registration.second = &data_10263910;
    registration.first = &data_100d35e8;
    fn_030ea284(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" unsigned data_104ce378;

extern "C" float data_104ce37c;

extern "C" float data_104ce380;

extern "C" unsigned data_104ce384;

extern "C" const float data_100d35f8;

extern "C" const float data_100d35fc;

extern "C" void fn_0250d3c4() {
    data_104ce378 = 0;
    data_104ce37c = data_100d35f8;
    data_104ce380 = data_100d35fc;
    data_104ce384 = 0x8004efu;
}

extern "C" bool fn_0250d404(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0250d410(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250d41c(void* p) { return false; }

extern "C" bool fn_0250d424(void* p) { return true; }

extern "C" bool fn_0250d42c(void* p) { return false; }

extern "C" bool fn_0250d434(void* p) { return false; }

extern "C" int fn_0250d44c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0250d454(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0250d474(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0250d47c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_1048b5b0, data_1048b5b4, data_100d35d8, Pointer,
                               data_10487c50, data_10487c54, data_100d35a8, Pointer, data_10485ecc,
                               data_10487120, data_100d3538);

extern "C" bool fn_0250d500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0250d5bc(void* arg0, unsigned arg1) {
    const unsigned flags = arg1;
    __schedule_barrier();
    if (arg0 != 0) {
        fn_0378da14((char*)arg0 + 4);
        if ((s32)flags & 1) {
            fn_0308e6d0(arg0);
        }
    }
}

extern "C" bool fn_0250d614(void* p) { return true; }

extern "C" bool fn_0250d61c(void* p) { return true; }

extern "C" void* fn_0250d624(void* p) { return (char*)p + 132; }
