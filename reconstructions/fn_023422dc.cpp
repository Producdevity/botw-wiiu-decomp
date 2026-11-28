#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10489140;
extern "C" RuntimeTag data_10489144;
extern "C" const RuntimeVTable data_10089dd0;
extern "C" unsigned data_1048778c;
extern "C" RuntimeTag data_10487790;
extern "C" const RuntimeVTable data_10089dc0;
extern "C" unsigned data_10487784;
extern "C" RuntimeTag data_10487788;
extern "C" const RuntimeVTable data_10089db0;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10089da0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10089d90;

typedef Pointer<&data_10489140, &data_10489144, &data_10089dd0> Type0;
typedef Pointer<&data_1048778c, &data_10487790, &data_10089dc0> Type1;
typedef Pointer<&data_10487784, &data_10487788, &data_10089db0> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10089da0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10089d90> Type4;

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

extern "C" bool fn_023422dc(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
