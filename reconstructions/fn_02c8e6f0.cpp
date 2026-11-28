#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048ff04;
extern "C" RuntimeTag data_10490fa4;
extern "C" const RuntimeVTable data_101cec94;
extern "C" unsigned data_10488a3c;
extern "C" RuntimeTag data_10488a40;
extern "C" const RuntimeVTable data_101cec84;
extern "C" unsigned data_10488a34;
extern "C" RuntimeTag data_10488a38;
extern "C" const RuntimeVTable data_101cec74;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_101cec64;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_101cec54;

typedef Pointer<&data_1048ff04, &data_10490fa4, &data_101cec94> Type0;
typedef Pointer<&data_10488a3c, &data_10488a40, &data_101cec84> Type1;
typedef Pointer<&data_10488a34, &data_10488a38, &data_101cec74> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_101cec64> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_101cec54> Type4;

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

extern "C" bool fn_02c8e6f0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
