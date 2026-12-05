#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03511c9c(void* object, unsigned flags);

extern "C" void fn_03518918(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" unsigned fn_03519520();

extern "C" unsigned fn_03519544();

extern "C" int fn_0353ab54(int, void*);

extern "C" void fn_035480d8(int, void*);

namespace {
struct Owner {
    char padding_0[176];
    char key[44];
    int handle;
};
} // namespace

extern "C" void fn_03518ad4(void* object) {
    int first;
    int second;

    first = fn_03519520();
    second = fn_03519544();
    if ((first != 0) && (second != 0)) {
        ((Owner*)object)->handle = fn_0353ab54(first, ((Owner*)object)->key);
        fn_035480d8(second, object);
    }
}

extern "C" void* fn_03519250(void* p) { return (char*)p + 4; }

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d54f0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d54f0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0351927c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_035192b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03519390(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03519398(void* p) { return false; }

extern "C" bool fn_035193a0(void* p) { return false; }

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_035193b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_035486b0, 0, 0>(object, release_flags);
}
