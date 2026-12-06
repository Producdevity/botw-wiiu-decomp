#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"

extern "C" unsigned fn_03517b84(void* p) { return *(unsigned*)((char*)p + 112); }

extern "C" void fn_03511f40(void*, void*);

namespace {
struct OneShotMemberTarget {
    char unknown_0[4];
    char member_4[0x60];
    unsigned char flag_64;
};
} // namespace

extern "C" void fn_03517ddc(void* object, void* argument) {
    int flag = static_cast<OneShotMemberTarget*>(object)->flag_64;
    if (flag == 0) {
        void* member = static_cast<OneShotMemberTarget*>(object)->member_4;
        fn_03511f40(member, argument);
        static_cast<OneShotMemberTarget*>(object)->flag_64 = 1;
    }
}

extern "C" void fn_03511fe4(void*, void*);

extern "C" void fn_03517e20(void* object, void* argument) {
    int flag = static_cast<OneShotMemberTarget*>(object)->flag_64;
    if (flag != 0) {
        void* member = static_cast<OneShotMemberTarget*>(object)->member_4;
        fn_03511fe4(member, argument);
        static_cast<OneShotMemberTarget*>(object)->flag_64 = 0;
    }
}

extern "C" unsigned data_10486c9c;

extern "C" RuntimeTag data_104941f0;

extern "C" const RuntimeVTable data_102d522c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d522c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104941f0;
    if (data_10486c9c == 0) {
        data_10486c9c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03517f6c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_03511c9c(void* object, unsigned flags);

extern "C" void fn_03517fa8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03518008(void* p) { return false; }
