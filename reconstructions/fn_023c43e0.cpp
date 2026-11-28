#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a6fc;
extern "C" RuntimeTag data_1048a700;
extern "C" const RuntimeVTable data_100a148c;
extern "C" unsigned data_1048909c;
extern "C" RuntimeTag data_10489098;
extern "C" const RuntimeVTable data_100a147c;
extern "C" unsigned data_1048908c;
extern "C" RuntimeTag data_10489088;
extern "C" const RuntimeVTable data_100a146c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100a144c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100a143c;

typedef Pointer<&data_1048a6fc, &data_1048a700, &data_100a148c> Type0;
typedef Pointer<&data_1048909c, &data_10489098, &data_100a147c> Type1;
typedef Pointer<&data_1048908c, &data_10489088, &data_100a146c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100a144c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100a143c> Type4;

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

extern "C" bool fn_023c43e0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
