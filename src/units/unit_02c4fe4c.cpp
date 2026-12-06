#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_02c4f010(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_02c4f04c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" int data_101c6014;

namespace {
struct TableOwnerBinding {
    int* table;
    void* owner;
};
} // namespace

extern "C" void fn_02c4f144(int storage, void* owner) {
    TableOwnerBinding* object = reinterpret_cast<TableOwnerBinding*>(storage);

    if (object != 0 || (object = static_cast<TableOwnerBinding*>(fn_0308e578(8U)), object != 0)) {
        object->owner = owner;
        object->table = &data_101c6014;
    }
}

extern "C" unsigned data_10486274;

extern "C" RuntimeTag data_10490d7c;

extern "C" const RuntimeVTable data_101c5fb4;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_101c5fb4; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490d7c;
    if (data_10486274 == 0) {
        data_10486274 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02c4f630(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_02c4f66c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c4f778(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_02c4f8b4(void* p) { return *(float*)((char*)p + 24); }

extern "C" void fn_02c4f8bc(void* p) { *((unsigned char*)p + 16) = 1; }

typedef int s32;

extern "C" s32 data_101c60a0;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_02c4f964(void* storage) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->vtable = &data_101c60a0;
    }
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02c4fad4(const unsigned* value) { return *value; }

extern "C" unsigned data_10513530;

extern "C" float data_10513534;

extern "C" float data_10513538;

extern "C" unsigned data_1051353c;

extern "C" const float data_101c6108;

extern "C" const float data_101c610c;

extern "C" void fn_02c4fe4c() {
    data_10513530 = 0;
    data_10513534 = data_101c6108;
    data_10513538 = data_101c610c;
    data_1051353c = 0x8004efu;
}
