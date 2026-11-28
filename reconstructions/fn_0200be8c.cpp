#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10486784;
extern "C" RuntimeTag data_10486788;
extern "C" const RuntimeVTable data_10002924;
extern "C" unsigned data_1048678c;
extern "C" RuntimeTag data_10486790;
extern "C" const RuntimeVTable data_100028d4;
extern "C" unsigned data_10485ce0;
extern "C" RuntimeTag data_10485ce4;
extern "C" const RuntimeVTable data_100028c4;
extern "C" unsigned data_10485cd8;
extern "C" RuntimeTag data_10485cdc;
extern "C" const RuntimeVTable data_100028b4;
extern "C" unsigned data_10485cd0;
extern "C" RuntimeTag data_10485cd4;
extern "C" const RuntimeVTable data_1000283c;

typedef Pointer<&data_10486784, &data_10486788, &data_10002924> Type0;
typedef Pointer<&data_1048678c, &data_10486790, &data_100028d4> Type1;
typedef Pointer<&data_10485ce0, &data_10485ce4, &data_100028c4> Type2;
typedef Token<&data_10485cd8, &data_10485cdc, &data_100028b4> Type3;
typedef Token<&data_10485cd0, &data_10485cd4, &data_1000283c> Type4;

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

extern "C" bool fn_0200be8c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
