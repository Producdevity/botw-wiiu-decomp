#include "botw/runtime_tag_query.h"

extern "C" bool fn_02b048d8(void* p) { return (*(unsigned*)((char*)p + 8) >> 9) & 1; }

extern "C" unsigned data_105095c8;

extern "C" float data_105095cc;

extern "C" float data_105095d0;

extern "C" unsigned data_105095d4;

extern "C" const float data_101aa1bc;

extern "C" const float data_101aa1c0;

extern "C" void fn_02b04c1c() {
    data_105095c8 = 0;
    data_105095cc = data_101aa1bc;
    data_105095d0 = data_101aa1c0;
    data_105095d4 = 0x8004efu;
}

extern "C" unsigned data_10485ce8;

extern "C" RuntimeTag data_10485cec;

extern "C" const RuntimeVTable data_101aa19c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_101aa19c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10485cec;
    if (data_10485ce8 == 0) {
        data_10485ce8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02b04c5c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
