#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048dd94;
extern "C" RuntimeTag data_1048dd98;
extern "C" const RuntimeVTable data_101632b8;
extern "C" unsigned data_1048dd8c;
extern "C" RuntimeTag data_1048dd90;
extern "C" const RuntimeVTable data_101632a8;
extern "C" unsigned data_1048dd74;
extern "C" RuntimeTag data_1048dd78;
extern "C" const RuntimeVTable data_10163298;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10163288;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10163278;

typedef Pointer<&data_1048dd94, &data_1048dd98, &data_101632b8> Type0;
typedef Pointer<&data_1048dd8c, &data_1048dd90, &data_101632a8> Type1;
typedef Pointer<&data_1048dd74, &data_1048dd78, &data_10163298> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10163288> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10163278> Type4;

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

extern "C" bool fn_02914560(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
