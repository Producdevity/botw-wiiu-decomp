#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c33858(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" const unsigned char data_101c2ffc[];

extern "C" void fn_039a43b0(void* object, unsigned flags);

extern "C" void fn_02c33898(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_101c2ffc;
        fn_039a43b0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" const unsigned char data_101c3114[];

extern "C" void fn_02c338f8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_101c3114;
        fn_039a43b0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_101c1764;

namespace {
struct VtableHolder {
    s32* vtable;
    s32 value;
};
} // namespace

extern "C" void fn_02c33c40(void* storage, s32 value) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = value;
        object->vtable = &data_101c1764;
    }
}

extern "C" unsigned char data_10463e84;

extern "C" void fn_02c3455c() { data_10463e84 = 1; }

extern "C" void fn_02c3456c() { data_10463e84 = 0; }

extern "C" unsigned char data_10463e85;

extern "C" void fn_02c3457c(int value) { data_10463e85 = value; }

extern "C" unsigned char data_10463e86;

extern "C" void fn_02c34588(int value) { data_10463e86 = value; }

extern "C" int data_10463e40;

extern "C" int data_10463e80;

extern "C" void fn_02c34604() { data_10463e80 = data_10463e40; }
