#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486210, data_1049236c, data_1027aeec, Token,
                            data_10486208, data_10490b24, data_1027aedc, Token, data_104861f8,
                            data_10490b20, data_1027aecc);

extern "C" bool fn_030be044(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030be524(void*, unsigned);

extern "C" unsigned char data_1027b05c[];

extern "C" void fn_030be468(void* self, int flags) {
    unsigned char* vtable = data_1027b05c;
    if (self != 0) {
        *(unsigned char**)((char*)self + 320) = vtable;
        fn_030be524(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" unsigned char data_1027b08c[];

extern "C" unsigned char data_1027b0c4[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030a5ab4(void* object, unsigned flags);

extern "C" void fn_030be4c8(void*);

extern "C" void fn_030be524(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 304)) = data_1027b08c;
        (*(const void**)((char*)object + 320)) = data_1027b0c4;
        fn_030be4c8(object);
        fn_030a5ab4((char*)object + 308, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char data_1027b19c[];

extern "C" void fn_030bea80(void* self, int flags) {
    unsigned char* vtable = data_1027b19c;
    if (self != 0) {
        *(unsigned char**)((char*)self + 320) = vtable;
        fn_030be524(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

namespace {
struct InferredObject {
    unsigned char padding_0[20];
    unsigned int value;
};
} // namespace

extern "C" bool fn_030beb90(const InferredObject* object) { return object->value != 0; }

namespace {
struct OutputView {
    unsigned char padding_0[20];
    unsigned field_14;
    unsigned field_18;
    unsigned field_1c;
    unsigned char field_20;
};
} // namespace

namespace {
inline void impl(OutputView* output) {
    output->field_14 = 0u;
    output->field_18 = 1u;
    output->field_1c = 0u;
    output->field_20 = 1u;
}
} // namespace

extern "C" void fn_030bebbc(void* output) { impl(static_cast<OutputView*>(output)); }

extern "C" void fn_030beda4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c6fdb4(int, int, int);

extern "C" void fn_030bee7c(int value, int index, int count) { fn_03c6fdb4(value, count, index); }

extern "C" void fn_030bf26c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030bf6b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030bf838(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10485d44;

extern "C" RuntimeTag data_10490d30;

extern "C" const RuntimeVTable data_1027b238;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1027b238; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490d30;
    if (data_10485d44 == 0) {
        data_10485d44 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_030bf84c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

typedef unsigned char u8;

typedef int s32;

typedef float f32;

namespace {
struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};
} // namespace

extern "C" u8 fn_030c05bc(void* left, void* right) {
    s32 equal = 0;
    if (((Vec4*)left)->x == ((Vec4*)right)->x && ((Vec4*)left)->y == ((Vec4*)right)->y &&
        ((Vec4*)left)->z == ((Vec4*)right)->z && ((Vec4*)left)->w == ((Vec4*)right)->w) {
        equal = 1;
    }
    return equal;
}
