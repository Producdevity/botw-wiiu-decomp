#include "botw/runtime_tag_query.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_10007e74;

namespace {
struct TableValueRecord {
    int value;
    int* table;
    int value_8;
    int value_c;
};
} // namespace

extern "C" void fn_0203e3c8(void* self, int value) {
    if (self != 0 || (self = fn_0308e578(0x10)) != 0) {
        TableValueRecord* object = static_cast<TableValueRecord*>(self);
        object->value = value;
        object->table = &data_10007e74;
        object->value_8 = 0;
        object->value_c = 0;
    }
}

extern "C" unsigned data_1049a1dc;

extern "C" float data_1049a1e0;

extern "C" float data_1049a1e4;

extern "C" unsigned data_1049a1e8;

extern "C" const float data_10007e6c;

extern "C" const float data_10007e70;

extern "C" void fn_0203f7dc() {
    data_1049a1dc = 0;
    data_1049a1e0 = data_10007e6c;
    data_1049a1e4 = data_10007e70;
    data_1049a1e8 = 0x8004efu;
}

extern "C" unsigned data_10486b64;

extern "C" RuntimeTag data_10486ba0;

extern "C" const RuntimeVTable data_10007d6c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10007d6c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486ba0;
    if (data_10486b64 == 0) {
        data_10486b64 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0203f81c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" int fn_0203f858(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 8); }

extern "C" int fn_0203f860(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 12); }
