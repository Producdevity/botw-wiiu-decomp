#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048ba10;
extern "C" RuntimeTag data_1048ba14;
extern "C" const RuntimeVTable data_100e0d10;
extern "C" unsigned data_1048b80c;
extern "C" RuntimeTag data_1048b810;
extern "C" const RuntimeVTable data_100e0d00;
extern "C" unsigned data_1048b804;
extern "C" RuntimeTag data_1048b808;
extern "C" const RuntimeVTable data_100e0cf0;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100e0ce0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100e0cd0;

typedef Pointer<&data_1048ba10, &data_1048ba14, &data_100e0d10> Type0;
typedef Pointer<&data_1048b80c, &data_1048b810, &data_100e0d00> Type1;
typedef Pointer<&data_1048b804, &data_1048b808, &data_100e0cf0> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100e0ce0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100e0cd0> Type4;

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

extern "C" bool fn_025644bc(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
