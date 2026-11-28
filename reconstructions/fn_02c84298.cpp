#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048fed4;
extern "C" RuntimeTag data_10490f78;
extern "C" const RuntimeVTable data_101cd34c;
extern "C" unsigned data_1048999c;
extern "C" RuntimeTag data_104899a0;
extern "C" const RuntimeVTable data_101cd33c;
extern "C" unsigned data_10487130;
extern "C" RuntimeTag data_10487158;
extern "C" const RuntimeVTable data_101cd31c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_101cd30c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_101cd2fc;

typedef Pointer<&data_1048fed4, &data_10490f78, &data_101cd34c> Type0;
typedef Pointer<&data_1048999c, &data_104899a0, &data_101cd33c> Type1;
typedef Pointer<&data_10487130, &data_10487158, &data_101cd31c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_101cd30c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_101cd2fc> Type4;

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

extern "C" bool fn_02c84298(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
