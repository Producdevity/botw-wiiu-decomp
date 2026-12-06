#include "botw/runtime_tag_query.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a0c068(void* storage) {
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

typedef int s32;

typedef float f32;

extern "C" void fn_03485f68(void*);

extern "C" void fn_03487920(void*);

extern "C" void fn_0348cfa4(void*, float);

extern "C" f32 data_10186ca4;

namespace {
struct Object {
    char unknown_0[0x18];
    s32 flags;
    char unknown_1c[0x10];
    void* child;
};
} // namespace

extern "C" void fn_02a0d02c(void* object) {
    Object* self = reinterpret_cast<Object*>(object);
    fn_0348cfa4(self->child, data_10186ca4);
    fn_03487920(self->child);
    fn_03485f68(self->child);
    self->flags |= 4;
}

struct HandleSlot;

struct HandleTarget;

extern "C" bool fn_0378da58(const HandleSlot* slot, const HandleTarget* target);

extern "C" bool fn_02a0d080(char* object, const HandleTarget* argument) {
    return fn_0378da58((const HandleSlot*)(object + 28), argument);
}

extern "C" bool fn_0378dacc(void*, void*);

extern "C" void fn_02a0d088(int value, void* other) { fn_0378dacc((void*)(value + 28), other); }

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_10186c40;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10186c40; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02a0ebac(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
