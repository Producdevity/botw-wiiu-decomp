#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104874d4;
extern "C" RuntimeTag data_104874d0;
extern "C" const RuntimeVTable data_100182a8;
extern "C" unsigned data_10487364;
extern "C" RuntimeTag data_10487368;
extern "C" const RuntimeVTable data_10018298;
extern "C" unsigned data_1048735c;
extern "C" RuntimeTag data_10487360;
extern "C" const RuntimeVTable data_10018288;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10018278;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10018268;

typedef Pointer<&data_104874d4, &data_104874d0, &data_100182a8> Type0;
typedef Pointer<&data_10487364, &data_10487368, &data_10018298> Type1;
typedef Pointer<&data_1048735c, &data_10487360, &data_10018288> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10018278> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10018268> Type4;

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

extern "C" bool fn_020c8a44(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
