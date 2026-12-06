#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"

extern "C" void fn_03511f40(void*, void*);

namespace {
struct OneShotMemberTarget {
    char unknown_0[4];
    char member_4[0x60];
    unsigned char flag_64;
    char unknown_65;
    char flag_66;
};
} // namespace

extern "C" void fn_03514fb0(void* self, void* other) {
    static_cast<OneShotMemberTarget*>(self)->flag_66 = 0;
    int done = static_cast<OneShotMemberTarget*>(self)->flag_64;
    if (done == 0) {
        fn_03511f40(static_cast<OneShotMemberTarget*>(self)->member_4, other);
        static_cast<OneShotMemberTarget*>(self)->flag_64 = 1;
    }
}

extern "C" unsigned data_10486c9c;

extern "C" RuntimeTag data_104941f0;

extern "C" const RuntimeVTable data_102d4c98;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d4c98; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104941f0;
    if (data_10486c9c == 0) {
        data_10486c9c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03515514(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_03511c9c(void* object, unsigned flags);

extern "C" void fn_03515550(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" bool fn_035155b0(void* p) { return false; }
