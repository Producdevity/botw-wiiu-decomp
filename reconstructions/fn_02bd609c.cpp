#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048fca4;
extern "C" RuntimeTag data_104905f8;
extern "C" const RuntimeVTable data_101ba5d0;
extern "C" unsigned data_1048fc90;
extern "C" RuntimeTag data_104905f4;
extern "C" const RuntimeVTable data_101ba5c0;
extern "C" unsigned data_1048fbdc;
extern "C" RuntimeTag data_10490534;
extern "C" const RuntimeVTable data_101ba5b0;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_101ba5a0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_101ba590;

typedef Pointer<&data_1048fca4, &data_104905f8, &data_101ba5d0> Type0;
typedef Pointer<&data_1048fc90, &data_104905f4, &data_101ba5c0> Type1;
typedef Pointer<&data_1048fbdc, &data_10490534, &data_101ba5b0> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_101ba5a0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_101ba590> Type4;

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

extern "C" bool fn_02bd609c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
