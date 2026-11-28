#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b11c;
extern "C" RuntimeTag data_1048b120;
extern "C" const RuntimeVTable data_100c44a8;
extern "C" unsigned data_104870dc;
extern "C" RuntimeTag data_1048b0e0;
extern "C" const RuntimeVTable data_100c4498;
extern "C" unsigned data_104870d8;
extern "C" RuntimeTag data_1048b0dc;
extern "C" const RuntimeVTable data_100c4488;
extern "C" unsigned data_10485cd8;
extern "C" RuntimeTag data_10485cdc;
extern "C" const RuntimeVTable data_100c4478;
extern "C" unsigned data_10485cd0;
extern "C" RuntimeTag data_10485cd4;
extern "C" const RuntimeVTable data_100c4400;

typedef Pointer<&data_1048b11c, &data_1048b120, &data_100c44a8> Type0;
typedef Pointer<&data_104870dc, &data_1048b0e0, &data_100c4498> Type1;
typedef Pointer<&data_104870d8, &data_1048b0dc, &data_100c4488> Type2;
typedef Token<&data_10485cd8, &data_10485cdc, &data_100c4478> Type3;
typedef Token<&data_10485cd0, &data_10485cd4, &data_100c4400> Type4;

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

extern "C" bool fn_0249b130(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
