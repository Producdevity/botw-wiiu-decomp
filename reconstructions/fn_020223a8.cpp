#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104867bc;
extern "C" RuntimeTag data_104867b8;
extern "C" const RuntimeVTable data_10003f64;
extern "C" unsigned data_10486330;
extern "C" RuntimeTag data_10486334;
extern "C" const RuntimeVTable data_10003f34;
extern "C" unsigned data_10485ce0;
extern "C" RuntimeTag data_10485ce4;
extern "C" const RuntimeVTable data_10003ed4;
extern "C" unsigned data_10485cd8;
extern "C" RuntimeTag data_10485cdc;
extern "C" const RuntimeVTable data_10003eb4;
extern "C" unsigned data_10485cd0;
extern "C" RuntimeTag data_10485cd4;
extern "C" const RuntimeVTable data_10003dc4;

typedef Pointer<&data_104867bc, &data_104867b8, &data_10003f64> Type0;
typedef Pointer<&data_10486330, &data_10486334, &data_10003f34> Type1;
typedef Pointer<&data_10485ce0, &data_10485ce4, &data_10003ed4> Type2;
typedef Token<&data_10485cd8, &data_10485cdc, &data_10003eb4> Type3;
typedef Token<&data_10485cd0, &data_10485cd4, &data_10003dc4> Type4;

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

extern "C" bool fn_020223a8(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
