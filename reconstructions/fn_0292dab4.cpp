#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048df64;
extern "C" RuntimeTag data_1048df68;
extern "C" const RuntimeVTable data_10168a5c;
extern "C" unsigned data_1048cf68;
extern "C" RuntimeTag data_1048cf64;
extern "C" const RuntimeVTable data_10168a4c;
extern "C" unsigned data_1048cf60;
extern "C" RuntimeTag data_1048cf5c;
extern "C" const RuntimeVTable data_10168a3c;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10168a2c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10168a1c;

typedef Pointer<&data_1048df64, &data_1048df68, &data_10168a5c> Type0;
typedef Pointer<&data_1048cf68, &data_1048cf64, &data_10168a4c> Type1;
typedef Pointer<&data_1048cf60, &data_1048cf5c, &data_10168a3c> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10168a2c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10168a1c> Type4;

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

extern "C" bool fn_0292dab4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
