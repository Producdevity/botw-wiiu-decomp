#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10489964;
extern "C" RuntimeTag data_10489968;
extern "C" const RuntimeVTable data_10078fcc;
extern "C" unsigned data_1048995c;
extern "C" RuntimeTag data_10489960;
extern "C" const RuntimeVTable data_10078fbc;
extern "C" unsigned data_1048994c;
extern "C" RuntimeTag data_10489950;
extern "C" const RuntimeVTable data_10078fac;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10078f9c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10078f8c;

typedef Pointer<&data_10489964, &data_10489968, &data_10078fcc> Type0;
typedef Pointer<&data_1048995c, &data_10489960, &data_10078fbc> Type1;
typedef Pointer<&data_1048994c, &data_10489950, &data_10078fac> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10078f9c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10078f8c> Type4;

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

extern "C" bool fn_022e1144(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
