#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048e224;
extern "C" RuntimeTag data_1048e228;
extern "C" const RuntimeVTable data_101705a4;
extern "C" unsigned data_1048e21c;
extern "C" RuntimeTag data_1048e220;
extern "C" const RuntimeVTable data_10170594;
extern "C" unsigned data_1048e214;
extern "C" RuntimeTag data_1048e218;
extern "C" const RuntimeVTable data_10170584;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10170574;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10170564;

typedef Pointer<&data_1048e224, &data_1048e228, &data_101705a4> Type0;
typedef Pointer<&data_1048e21c, &data_1048e220, &data_10170594> Type1;
typedef Pointer<&data_1048e214, &data_1048e218, &data_10170584> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10170574> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10170564> Type4;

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

extern "C" bool fn_0296c890(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
