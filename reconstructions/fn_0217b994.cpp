#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104880d0;
extern "C" RuntimeTag data_104880d4;
extern "C" const RuntimeVTable data_10036d30;
extern "C" unsigned data_104880c8;
extern "C" RuntimeTag data_104880cc;
extern "C" const RuntimeVTable data_10036d20;
extern "C" unsigned data_104880c0;
extern "C" RuntimeTag data_104880c4;
extern "C" const RuntimeVTable data_10036d10;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10036d00;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10036cf0;

typedef Pointer<&data_104880d0, &data_104880d4, &data_10036d30> Type0;
typedef Pointer<&data_104880c8, &data_104880cc, &data_10036d20> Type1;
typedef Pointer<&data_104880c0, &data_104880c4, &data_10036d10> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10036d00> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10036cf0> Type4;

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

extern "C" bool fn_0217b994(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
