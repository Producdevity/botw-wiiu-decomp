#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03511c9c(void* object, unsigned flags);

extern "C" void fn_035163fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_10486c9c;

extern "C" RuntimeTag data_104941f0;

extern "C" const RuntimeVTable data_102d50bc;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d50bc; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104941f0;
    if (data_10486c9c == 0) {
        data_10486c9c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03517a68(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_03517aa4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}
