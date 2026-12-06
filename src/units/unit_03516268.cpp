#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03511c9c(void* object, unsigned flags);

extern "C" void fn_03515d94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" void fn_03511fe4(void*, void*);

namespace {
struct OneShotMemberTarget {
    char unknown_0[4];
    char member_4[0x60];
    unsigned char flag_64;
};
} // namespace

extern "C" void fn_03516164(void* object, void* argument) {
    int flag = static_cast<OneShotMemberTarget*>(object)->flag_64;
    if (flag != 0) {
        void* member = static_cast<OneShotMemberTarget*>(object)->member_4;
        fn_03511fe4(member, argument);
        static_cast<OneShotMemberTarget*>(object)->flag_64 = 0;
    }
}

extern "C" unsigned data_10486c9c;

extern "C" RuntimeTag data_104941f0;

extern "C" const RuntimeVTable data_102d4f54;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d4f54; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104941f0;
    if (data_10486c9c == 0) {
        data_10486c9c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_035162e0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_0351631c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0351637c(void* p) { return false; }
