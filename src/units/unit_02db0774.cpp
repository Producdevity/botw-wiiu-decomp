#include "botw/teardown.h"

extern "C" void fn_02db0734(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_101e99d0;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_02db07c8(void* storage) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->vtable = &data_101e99d0;
    }
}
