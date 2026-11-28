#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b0e4;
extern "C" RuntimeTag data_1048b0e8;
extern "C" const RuntimeVTable data_100c391c;
extern "C" unsigned data_104870dc;
extern "C" RuntimeTag data_1048b0e0;
extern "C" const RuntimeVTable data_100c390c;
extern "C" unsigned data_104870d8;
extern "C" RuntimeTag data_1048b0dc;
extern "C" const RuntimeVTable data_100c38fc;
extern "C" unsigned data_10485cd8;
extern "C" RuntimeTag data_10485cdc;
extern "C" const RuntimeVTable data_100c38ec;
extern "C" unsigned data_10485cd0;
extern "C" RuntimeTag data_10485cd4;
extern "C" const RuntimeVTable data_100c38dc;

typedef Pointer<&data_1048b0e4, &data_1048b0e8, &data_100c391c> Type0;
typedef Pointer<&data_104870dc, &data_1048b0e0, &data_100c390c> Type1;
typedef Pointer<&data_104870d8, &data_1048b0dc, &data_100c38fc> Type2;
typedef Token<&data_10485cd8, &data_10485cdc, &data_100c38ec> Type3;
typedef Token<&data_10485cd0, &data_10485cd4, &data_100c38dc> Type4;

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

extern "C" bool fn_02499f08(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
