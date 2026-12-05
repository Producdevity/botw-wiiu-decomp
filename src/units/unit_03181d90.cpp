#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" float fn_03180f5c(void* p) { return *(float*)((char*)p + 60); }

extern "C" void fn_03180fb8(void* object, unsigned flags);

extern "C" void fn_03180f64(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03180fb8, 0, 0>(object, release_flags);
}

extern "C" unsigned data_1054b844;

extern "C" float data_1054b848;

extern "C" float data_1054b84c;

extern "C" unsigned data_1054b850;

extern "C" const float data_1028b654;

extern "C" const float data_1028b648;

extern "C" void fn_03181d90() {
    data_1054b844 = 0;
    data_1054b848 = data_1028b654;
    data_1054b84c = data_1028b648;
    data_1054b850 = 0x8004efu;
}

extern "C" unsigned data_10486848;

extern "C" RuntimeTag data_104927c8;

extern "C" const RuntimeVTable data_1028b620;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1028b620; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104927c8;
    if (data_10486848 == 0) {
        data_10486848 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03181dd0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
