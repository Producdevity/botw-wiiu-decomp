#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104878a8;
extern "C" RuntimeTag data_104878a4;
extern "C" const RuntimeVTable data_1002362c;
extern "C" unsigned data_104877a8;
extern "C" RuntimeTag data_104877a4;
extern "C" const RuntimeVTable data_1002361c;
extern "C" unsigned data_104877a0;
extern "C" RuntimeTag data_1048779c;
extern "C" const RuntimeVTable data_1002360c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100235fc;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100235ec;

typedef Pointer<&data_104878a8, &data_104878a4, &data_1002362c> Type0;
typedef Pointer<&data_104877a8, &data_104877a4, &data_1002361c> Type1;
typedef Pointer<&data_104877a0, &data_1048779c, &data_1002360c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100235fc> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100235ec> Type4;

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

extern "C" bool fn_0210dc38(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
