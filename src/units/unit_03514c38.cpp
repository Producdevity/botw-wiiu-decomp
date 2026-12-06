#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"

typedef signed char s8;

extern "C" int fn_035145c0(void*);

extern "C" void fn_0351edbc(void*);

namespace {
struct Owner {
    char unknown_0[0x1A8];
    s8 flag;
};
struct OwnerFlagTarget {
    char unknown_0[0x70];
    Owner* owner;
    void* target;
};
} // namespace

extern "C" void fn_0351462c(void* object) {
    static_cast<OwnerFlagTarget*>(object)->owner->flag = 1;
    if (fn_035145c0(object) != 0) {
        fn_0351edbc(static_cast<OwnerFlagTarget*>(object)->target);
    }
}

extern "C" unsigned data_10486c9c;

extern "C" RuntimeTag data_104941f0;

extern "C" const RuntimeVTable data_102d4b34;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d4b34; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104941f0;
    if (data_10486c9c == 0) {
        data_10486c9c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03514c98(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_03511c9c(void* object, unsigned flags);

extern "C" void fn_03514cd4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03514d34(void* p) { return false; }
