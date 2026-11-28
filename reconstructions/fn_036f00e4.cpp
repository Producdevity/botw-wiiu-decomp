#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10495d68;
extern "C" RuntimeTag data_10495d64;
extern "C" const RuntimeVTable data_10306d68;
extern "C" unsigned data_10495d50;
extern "C" RuntimeTag data_10495d4c;
extern "C" const RuntimeVTable data_10306be0;
extern "C" unsigned data_10490498;
extern "C" RuntimeTag data_10495d48;
extern "C" const RuntimeVTable data_10306bd0;
extern "C" unsigned data_10490494;
extern "C" RuntimeTag data_10495d40;
extern "C" const RuntimeVTable data_10306bc0;
extern "C" unsigned data_10490490;
extern "C" RuntimeTag data_104957dc;
extern "C" const RuntimeVTable data_10306b70;

typedef Pointer<&data_10495d68, &data_10495d64, &data_10306d68> Type0;
typedef Pointer<&data_10495d50, &data_10495d4c, &data_10306be0> Type1;
typedef Pointer<&data_10490498, &data_10495d48, &data_10306bd0> Type2;
typedef Token<&data_10490494, &data_10495d40, &data_10306bc0> Type3;
typedef Token<&data_10490490, &data_104957dc, &data_10306b70> Type4;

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

extern "C" bool fn_036f00e4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
