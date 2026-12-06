#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02db02d8(void* storage) { return zeroed_pair::construct(storage); }

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_101e9990;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_02db0318(void* storage) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->vtable = &data_101e9990;
    }
}

extern "C" void fn_02db047c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int data_101e99b0;

namespace {
struct ValueTablePair {
    int value;
    int* table;
};
} // namespace

extern "C" void fn_02db05d0(void* storage) {
    ValueTablePair* object = static_cast<ValueTablePair*>(storage);

    if (object != 0 || (object = static_cast<ValueTablePair*>(fn_0308e578(8U)), object != 0)) {
        object->value = 0;
        object->table = &data_101e99b0;
    }
}
