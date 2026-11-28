#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b814;
extern "C" RuntimeTag data_1048b818;
extern "C" const RuntimeVTable data_100daae8;
extern "C" unsigned data_1048b80c;
extern "C" RuntimeTag data_1048b810;
extern "C" const RuntimeVTable data_100daad8;
extern "C" unsigned data_1048b804;
extern "C" RuntimeTag data_1048b808;
extern "C" const RuntimeVTable data_100daac8;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100daab8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100daaa8;

typedef Pointer<&data_1048b814, &data_1048b818, &data_100daae8> Type0;
typedef Pointer<&data_1048b80c, &data_1048b810, &data_100daad8> Type1;
typedef Pointer<&data_1048b804, &data_1048b808, &data_100daac8> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100daab8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100daaa8> Type4;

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

extern "C" bool fn_02543370(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
