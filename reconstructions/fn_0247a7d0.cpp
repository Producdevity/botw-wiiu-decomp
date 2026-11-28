#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048797c;
extern "C" RuntimeTag data_10488f7c;
extern "C" const RuntimeVTable data_100bfeb4;
extern "C" unsigned data_10486468;
extern "C" RuntimeTag data_1048646c;
extern "C" const RuntimeVTable data_100bfea4;
extern "C" unsigned data_10485ce0;
extern "C" RuntimeTag data_10485ce4;
extern "C" const RuntimeVTable data_100bfe94;
extern "C" unsigned data_10485cd8;
extern "C" RuntimeTag data_10485cdc;
extern "C" const RuntimeVTable data_100bfe84;
extern "C" unsigned data_10485cd0;
extern "C" RuntimeTag data_10485cd4;
extern "C" const RuntimeVTable data_100bfe64;

typedef Pointer<&data_1048797c, &data_10488f7c, &data_100bfeb4> Type0;
typedef Pointer<&data_10486468, &data_1048646c, &data_100bfea4> Type1;
typedef Pointer<&data_10485ce0, &data_10485ce4, &data_100bfe94> Type2;
typedef Token<&data_10485cd8, &data_10485cdc, &data_100bfe84> Type3;
typedef Token<&data_10485cd0, &data_10485cd4, &data_100bfe64> Type4;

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

extern "C" bool fn_0247a7d0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
