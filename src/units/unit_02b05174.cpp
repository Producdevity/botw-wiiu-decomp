#include "botw/runtime_tag_query.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02b04c9c(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x48;
        fn_0378da14(handle);
        fn_0378da14(object);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02b04cf4(void* p) { return false; }

extern "C" unsigned data_10485ce8;

extern "C" RuntimeTag data_10485cec;

extern "C" const RuntimeVTable data_101aa21c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_101aa21c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10485cec;
    if (data_10485ce8 == 0) {
        data_10485ce8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02b051c8(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
