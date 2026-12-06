#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0332cd24(void* object, unsigned flags);

extern "C" void fn_029b2ca8(void* object, unsigned flags) {
    teardown::destroy<fn_0332cd24, 0, 0>(object, flags);
}

extern "C" void fn_0332cf9c(void* context);

extern "C" void fn_029b2d40(void* context);

extern "C" void fn_029b2f4c(void* context) {
    __schedule_barrier();
    fn_0332cf9c(context);
    fn_029b2d40(context);
}

typedef int s32;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_0332d00c(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10179b08;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0xD8];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029b2f84(void* object) {
    Registration registration;

    fn_0332d00c(object);
    registration.second = &data_10263910;
    registration.first = &data_10179b08;
    fn_030ff774(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" unsigned data_104f66e8;

extern "C" float data_104f66ec;

extern "C" float data_104f66f0;

extern "C" unsigned data_104f66f4;

extern "C" const float data_10179b20;

extern "C" const float data_10179b24;

extern "C" void fn_029b2fd8() {
    data_104f66e8 = 0;
    data_104f66ec = data_10179b20;
    data_104f66f0 = data_10179b24;
    data_104f66f4 = 0x8004efu;
}
