#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048c478;
extern "C" RuntimeTag data_1048c474;
extern "C" const RuntimeVTable data_10108bc0;
extern "C" unsigned data_1048c470;
extern "C" RuntimeTag data_1048c46c;
extern "C" const RuntimeVTable data_10108bb0;
extern "C" unsigned data_1048b6fc;
extern "C" RuntimeTag data_1048b700;
extern "C" const RuntimeVTable data_10108ba0;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10108b90;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10108b80;

typedef Pointer<&data_1048c478, &data_1048c474, &data_10108bc0> Type0;
typedef Pointer<&data_1048c470, &data_1048c46c, &data_10108bb0> Type1;
typedef Pointer<&data_1048b6fc, &data_1048b700, &data_10108ba0> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10108b90> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10108b80> Type4;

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

extern "C" bool fn_02684df0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
