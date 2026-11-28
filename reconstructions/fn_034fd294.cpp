#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10493c20;
extern "C" RuntimeTag data_10493fcc;
extern "C" const RuntimeVTable data_102d0d18;
extern "C" unsigned data_10493c1c;
extern "C" RuntimeTag data_10493fc8;
extern "C" const RuntimeVTable data_102d0d08;
extern "C" unsigned data_10485f08;
extern "C" RuntimeTag data_1048b0d8;
extern "C" const RuntimeVTable data_102d0cf8;
extern "C" unsigned data_10485eec;
extern "C" RuntimeTag data_104868ec;
extern "C" const RuntimeVTable data_102d0ce8;
extern "C" unsigned data_10485ee8;
extern "C" RuntimeTag data_10486a8c;
extern "C" const RuntimeVTable data_102d0cd8;

typedef Pointer<&data_10493c20, &data_10493fcc, &data_102d0d18> Type0;
typedef Pointer<&data_10493c1c, &data_10493fc8, &data_102d0d08> Type1;
typedef Pointer<&data_10485f08, &data_1048b0d8, &data_102d0cf8> Type2;
typedef Token<&data_10485eec, &data_104868ec, &data_102d0ce8> Type3;
typedef Token<&data_10485ee8, &data_10486a8c, &data_102d0cd8> Type4;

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

extern "C" bool fn_034fd294(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
