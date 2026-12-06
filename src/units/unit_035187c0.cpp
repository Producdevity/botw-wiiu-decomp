#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03511c9c(void* object, unsigned flags);

extern "C" void fn_03518088(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" void fn_03511f40(void*, void*);

namespace {
struct OneShotMemberTarget {
    char unknown_0[4];
    char member_4[0x60];
    unsigned char flag_64;
};
} // namespace

extern "C" void fn_035182b8(void* object, void* argument) {
    int flag = static_cast<OneShotMemberTarget*>(object)->flag_64;
    if (flag == 0) {
        void* member = static_cast<OneShotMemberTarget*>(object)->member_4;
        fn_03511f40(member, argument);
        static_cast<OneShotMemberTarget*>(object)->flag_64 = 1;
    }
}

extern "C" void fn_03511fe4(void*, void*);

extern "C" void fn_035182fc(void* object, void* argument) {
    int flag = static_cast<OneShotMemberTarget*>(object)->flag_64;
    if (flag != 0) {
        void* member = static_cast<OneShotMemberTarget*>(object)->member_4;
        fn_03511fe4(member, argument);
        static_cast<OneShotMemberTarget*>(object)->flag_64 = 0;
    }
}

extern "C" unsigned data_10486c9c;

extern "C" RuntimeTag data_104941f0;

extern "C" const RuntimeVTable data_102d5394;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d5394; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104941f0;
    if (data_10486c9c == 0) {
        data_10486c9c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_035187fc(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_03518838(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03511c9c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03518898(void* p) { return false; }
