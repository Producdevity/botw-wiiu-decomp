#include "botw/runtime_tag_query.h"

struct Opaque_032c3d18 {
    unsigned char unknown_00[20];
    const void* vtable;
};
extern "C" const unsigned char data_102a77d4[];

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_032c37b4(void* object);

extern "C" void fn_032c3d18(Opaque_032c3d18* object, unsigned flags) {
    if (object) {
        void* self = object;
        object->vtable = data_102a77d4;
        fn_032c37b4(self);
        fn_0378da14(object);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_032c3d7c(void* p) { return false; }

extern "C" unsigned data_10485ce8;

extern "C" RuntimeTag data_10485cec;

extern "C" const RuntimeVTable data_102a77bc;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102a77bc; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10485cec;
    if (data_10485ce8 == 0) {
        data_10485ce8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_032c3d84(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

namespace {
struct InferredInner {
    unsigned char padding_0[632];
    float value;
};

struct InferredObject {
    InferredInner* inner;
};
} // namespace

extern "C" float fn_032c41b4(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned data_1054d25c;

extern "C" float data_1054d260;

extern "C" float data_1054d264;

extern "C" unsigned data_1054d268;

extern "C" const float data_102a787c;

extern "C" const float data_102a7880;

extern "C" void fn_032c69b8() {
    data_1054d25c = 0;
    data_1054d260 = data_102a787c;
    data_1054d264 = data_102a7880;
    data_1054d268 = 0x8004efu;
}
