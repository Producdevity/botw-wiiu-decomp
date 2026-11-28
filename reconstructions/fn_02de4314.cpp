#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10486450;
extern "C" RuntimeTag data_1048b630;
extern "C" const RuntimeVTable data_101ee3f0;
extern "C" unsigned data_10486448;
extern "C" RuntimeTag data_1048b62c;
extern "C" const RuntimeVTable data_101ee3d0;
extern "C" unsigned data_10486418;
extern "C" RuntimeTag data_1048b628;
extern "C" const RuntimeVTable data_101ee3c0;
extern "C" unsigned data_10486218;
extern "C" RuntimeTag data_1048b624;
extern "C" const RuntimeVTable data_101ee3b0;
extern "C" unsigned data_10486204;
extern "C" RuntimeTag data_1048b620;
extern "C" const RuntimeVTable data_101ee3a0;

typedef Pointer<&data_10486450, &data_1048b630, &data_101ee3f0> Type0;
typedef Pointer<&data_10486448, &data_1048b62c, &data_101ee3d0> Type1;
typedef Pointer<&data_10486418, &data_1048b628, &data_101ee3c0> Type2;
typedef Token<&data_10486218, &data_1048b624, &data_101ee3b0> Type3;
typedef Token<&data_10486204, &data_1048b620, &data_101ee3a0> Type4;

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

extern "C" bool fn_02de4314(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
