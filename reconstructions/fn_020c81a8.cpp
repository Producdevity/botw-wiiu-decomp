#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104874c8;
extern "C" RuntimeTag data_104874cc;
extern "C" const RuntimeVTable data_10018130;
extern "C" unsigned data_104873cc;
extern "C" RuntimeTag data_104873d0;
extern "C" const RuntimeVTable data_10018120;
extern "C" unsigned data_104873c4;
extern "C" RuntimeTag data_104873c8;
extern "C" const RuntimeVTable data_10018110;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10018100;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100180f0;

typedef Pointer<&data_104874c8, &data_104874cc, &data_10018130> Type0;
typedef Pointer<&data_104873cc, &data_104873d0, &data_10018120> Type1;
typedef Pointer<&data_104873c4, &data_104873c8, &data_10018110> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10018100> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100180f0> Type4;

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

extern "C" bool fn_020c81a8(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
