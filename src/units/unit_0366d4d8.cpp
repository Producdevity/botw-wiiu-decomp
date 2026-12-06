#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0366c228(void*) {}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0366c22c(void* storage) {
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

extern "C" void fn_0366c4ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_103023f4[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0366c4ac(void* object, unsigned flags);

extern "C" void fn_03670f78(void*, void*);

namespace {
struct Object {
    unsigned char unknown_0[0xC];
    const void* vtable;
    unsigned char unknown_10[0x4C];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_0366c4c0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        static_cast<Object*>(object)->vtable = data_103023f4;
        fn_0366c4ac(static_cast<Object*>(object)->member, 2U);
        fn_03670f78(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" char* data_1047ebc8;

extern "C" int fn_0366c52c() { return *(int*)(data_1047ebc8 + 28); }

namespace {
struct InferredInner {
    float value;
};

struct InferredObject {
    unsigned char unknown_0[16];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_0366d474(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned data_10558b28;

extern "C" float data_10558b2c;

extern "C" float data_10558b30;

extern "C" unsigned data_10558b34;

extern "C" const float data_103023ec;

extern "C" const float data_103023f0;

extern "C" void fn_0366d4d8() {
    data_10558b28 = 0;
    data_10558b2c = data_103023ec;
    data_10558b30 = data_103023f0;
    data_10558b34 = 0x8004efu;
}
