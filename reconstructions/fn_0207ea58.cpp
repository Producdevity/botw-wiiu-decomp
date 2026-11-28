#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10486fcc;
extern "C" RuntimeTag data_10486fd0;
extern "C" const RuntimeVTable data_1000e7fc;
extern "C" unsigned data_10486f44;
extern "C" RuntimeTag data_10486f48;
extern "C" const RuntimeVTable data_1000e7ec;
extern "C" unsigned data_10486f38;
extern "C" RuntimeTag data_10486f3c;
extern "C" const RuntimeVTable data_1000e7dc;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1000e7cc;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1000e7bc;

typedef Pointer<&data_10486fcc, &data_10486fd0, &data_1000e7fc> Type0;
typedef Pointer<&data_10486f44, &data_10486f48, &data_1000e7ec> Type1;
typedef Pointer<&data_10486f38, &data_10486f3c, &data_1000e7dc> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1000e7cc> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1000e7bc> Type4;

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

extern "C" bool fn_0207ea58(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
