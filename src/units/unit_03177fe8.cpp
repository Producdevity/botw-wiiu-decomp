#include "botw/runtime_tag_query.h"

struct Opaque_03177ba0 {
    unsigned char padding_0[92];
    unsigned int value;
};

extern "C" bool fn_03177ba0(const Opaque_03177ba0* object) { return object->value != 0; }

extern "C" unsigned data_1054b748;

extern "C" float data_1054b74c;

extern "C" float data_1054b750;

extern "C" unsigned data_1054b754;

extern "C" const float data_1028b0d4;

extern "C" const float data_1028b0d8;

extern "C" void fn_03177fe8() {
    data_1054b748 = 0;
    data_1054b74c = data_1028b0d4;
    data_1054b750 = data_1028b0d8;
    data_1054b754 = 0x8004efu;
}

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_1028b058;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1028b058; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03178028(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
