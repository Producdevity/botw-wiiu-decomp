#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b0f4;
extern "C" RuntimeTag data_1048b0f8;
extern "C" const RuntimeVTable data_100c3e68;
extern "C" unsigned data_1048b0ec;
extern "C" RuntimeTag data_1048b0f0;
extern "C" const RuntimeVTable data_100c3e58;
extern "C" unsigned data_104870d8;
extern "C" RuntimeTag data_1048b0dc;
extern "C" const RuntimeVTable data_100c3e48;
extern "C" unsigned data_10485cd8;
extern "C" RuntimeTag data_10485cdc;
extern "C" const RuntimeVTable data_100c3e38;
extern "C" unsigned data_10485cd0;
extern "C" RuntimeTag data_10485cd4;
extern "C" const RuntimeVTable data_100c3e28;

typedef Pointer<&data_1048b0f4, &data_1048b0f8, &data_100c3e68> Type0;
typedef Pointer<&data_1048b0ec, &data_1048b0f0, &data_100c3e58> Type1;
typedef Pointer<&data_104870d8, &data_1048b0dc, &data_100c3e48> Type2;
typedef Token<&data_10485cd8, &data_10485cdc, &data_100c3e38> Type3;
typedef Token<&data_10485cd0, &data_10485cd4, &data_100c3e28> Type4;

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

extern "C" bool fn_0249a44c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
