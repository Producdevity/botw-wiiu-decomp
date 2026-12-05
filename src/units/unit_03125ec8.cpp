#include "botw/runtime_tag_query.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_031259e4(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x1c), 2);
        fn_0378da14(object);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_03125a40(void* p) { return false; }

extern "C" unsigned data_1054b2a8;

extern "C" float data_1054b2ac;

extern "C" float data_1054b2b0;

extern "C" unsigned data_1054b2b4;

extern "C" const float data_10283fa0;

extern "C" const float data_10283fa4;

extern "C" void fn_03125ec8() {
    data_1054b2a8 = 0;
    data_1054b2ac = data_10283fa0;
    data_1054b2b0 = data_10283fa4;
    data_1054b2b4 = 0x8004efu;
}

extern "C" unsigned data_10485ce8;

extern "C" RuntimeTag data_10485cec;

extern "C" const RuntimeVTable data_10283f80;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10283f80; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10485cec;
    if (data_10485ce8 == 0) {
        data_10485ce8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03125f2c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
