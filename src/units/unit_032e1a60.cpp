#include "botw/runtime_tag_query.h"

extern "C" bool fn_032e0338(void* p) { return false; }

typedef unsigned char u8;

typedef int s32;

extern "C" bool fn_03485c18(const void*);

namespace {
struct Owner {
    char unknown_0[0x50];
    void* child;
};
} // namespace

extern "C" u8 fn_032e0348(void* object) {
    Owner* owner = (Owner*)object;
    s32 result;
    void* child;

    child = owner->child;
    result = 1;
    if ((child != 0) && (fn_03485c18(child) != 0)) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_032e0390(void* p) { return true; }

namespace {
struct Context {
    char unknown_0[0x394];
    void* field_394;
};

struct ContextBindingTarget {
    char unknown_0[4];
    Context* context;
    char sub[0xEC];
    int first;
    int second;
};
} // namespace

extern "C" void fn_032e0620(void*);

extern "C" void fn_032f9348(void*, void*);

extern "C" int fn_032e07b8(void* self, void* context) {
    ContextBindingTarget* object = static_cast<ContextBindingTarget*>(self);
    object->context = (Context*)context;
    fn_032f9348(object->sub, object->context->field_394);
    object->second = 0;
    object->first = 0;
    fn_032e0620(self);
    return 1;
}

extern "C" unsigned data_104862fc;

extern "C" RuntimeTag data_104868c8;

extern "C" const RuntimeVTable data_102ab3f0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102ab3f0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104868c8;
    if (data_104862fc == 0) {
        data_104862fc = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_032e1b84(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_032e1bc4() {}

extern "C" const float data_102ab3e8;

extern "C" float fn_032e1bc8(void* p) { return data_102ab3e8; }

extern "C" bool fn_032e1bd4(void* p) { return false; }

extern "C" const float data_102ab43c;

extern "C" float fn_032e1bdc(void* p) { return data_102ab43c; }
