#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048aaac;
extern "C" RuntimeTag data_1048aab0;
extern "C" const RuntimeVTable data_100ad110;
extern "C" unsigned data_10489f20;
extern "C" RuntimeTag data_10489f1c;
extern "C" const RuntimeVTable data_100ad100;
extern "C" unsigned data_104875b8;
extern "C" RuntimeTag data_104875bc;
extern "C" const RuntimeVTable data_100ad0f0;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100ad0e0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100ad0d0;

typedef Pointer<&data_1048aaac, &data_1048aab0, &data_100ad110> Type0;
typedef Pointer<&data_10489f20, &data_10489f1c, &data_100ad100> Type1;
typedef Pointer<&data_104875b8, &data_104875bc, &data_100ad0f0> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100ad0e0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100ad0d0> Type4;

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

extern "C" bool fn_0240fbbc(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
