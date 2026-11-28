#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104880e8;
extern "C" RuntimeTag data_104880ec;
extern "C" const RuntimeVTable data_10036ee4;
extern "C" unsigned data_104880e0;
extern "C" RuntimeTag data_104880e4;
extern "C" const RuntimeVTable data_10036ed4;
extern "C" unsigned data_104880d8;
extern "C" RuntimeTag data_104880dc;
extern "C" const RuntimeVTable data_10036ec4;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10036eb4;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10036ea4;

typedef Pointer<&data_104880e8, &data_104880ec, &data_10036ee4> Type0;
typedef Pointer<&data_104880e0, &data_104880e4, &data_10036ed4> Type1;
typedef Pointer<&data_104880d8, &data_104880dc, &data_10036ec4> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10036eb4> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10036ea4> Type4;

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

extern "C" bool fn_0217bddc(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
