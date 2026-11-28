#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b2f4;
extern "C" RuntimeTag data_1048b2f8;
extern "C" const RuntimeVTable data_100cb110;
extern "C" unsigned data_1048b2f0;
extern "C" RuntimeTag data_1048b2ec;
extern "C" const RuntimeVTable data_100cb100;
extern "C" unsigned data_1048b2a0;
extern "C" RuntimeTag data_1048b29c;
extern "C" const RuntimeVTable data_100cb0f0;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100cb0e0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100cb0d0;

typedef Pointer<&data_1048b2f4, &data_1048b2f8, &data_100cb110> Type0;
typedef Pointer<&data_1048b2f0, &data_1048b2ec, &data_100cb100> Type1;
typedef Pointer<&data_1048b2a0, &data_1048b29c, &data_100cb0f0> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100cb0e0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100cb0d0> Type4;

static inline int level4(const RuntimeTag* other) {
    return other == &Type4::get();
}

static inline unsigned level3(const RuntimeTag* other) {
    if (other == &Type3::get())
        return 1u;
    return level4(other);
}

static inline bool level2(const RuntimeTag* other) {
    const RuntimeTag* cls = Type2::get();
    if (other == cls)
        return true;
    return level3(other);
}

static inline unsigned level1(const RuntimeTag* other) {
    unsigned result = other == Type1::get() ? 1u : level2(other);
    return result & 0xffu;
}

extern "C" bool fn_024dd63c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
