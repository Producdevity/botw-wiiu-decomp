#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b1f4;
extern "C" RuntimeTag data_1048b1f8;
extern "C" const RuntimeVTable data_100c841c;
extern "C" unsigned data_1048b1ec;
extern "C" RuntimeTag data_1048b1f0;
extern "C" const RuntimeVTable data_100c840c;
extern "C" unsigned data_1048b1e4;
extern "C" RuntimeTag data_1048b1e8;
extern "C" const RuntimeVTable data_100c83fc;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100c83ec;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100c83dc;

typedef Pointer<&data_1048b1f4, &data_1048b1f8, &data_100c841c> Type0;
typedef Pointer<&data_1048b1ec, &data_1048b1f0, &data_100c840c> Type1;
typedef Pointer<&data_1048b1e4, &data_1048b1e8, &data_100c83fc> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100c83ec> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100c83dc> Type4;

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

extern "C" bool fn_024c6414(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
