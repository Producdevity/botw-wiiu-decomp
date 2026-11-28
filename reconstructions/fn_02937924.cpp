#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048e070;
extern "C" RuntimeTag data_1048e074;
extern "C" const RuntimeVTable data_1016ace4;
extern "C" unsigned data_1048dea8;
extern "C" RuntimeTag data_1048dea4;
extern "C" const RuntimeVTable data_1016acd4;
extern "C" unsigned data_1048cba8;
extern "C" RuntimeTag data_1048cbac;
extern "C" const RuntimeVTable data_1016acc4;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1016acb4;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1016aca4;

typedef Pointer<&data_1048e070, &data_1048e074, &data_1016ace4> Type0;
typedef Pointer<&data_1048dea8, &data_1048dea4, &data_1016acd4> Type1;
typedef Pointer<&data_1048cba8, &data_1048cbac, &data_1016acc4> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1016acb4> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1016aca4> Type4;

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

extern "C" bool fn_02937924(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
