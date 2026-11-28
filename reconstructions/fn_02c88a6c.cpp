#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048fee8;
extern "C" RuntimeTag data_10490f8c;
extern "C" const RuntimeVTable data_101cdb88;
extern "C" unsigned data_1048999c;
extern "C" RuntimeTag data_104899a0;
extern "C" const RuntimeVTable data_101cdb78;
extern "C" unsigned data_10487130;
extern "C" RuntimeTag data_10487158;
extern "C" const RuntimeVTable data_101cdb68;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_101cdb58;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_101cdb48;

typedef Pointer<&data_1048fee8, &data_10490f8c, &data_101cdb88> Type0;
typedef Pointer<&data_1048999c, &data_104899a0, &data_101cdb78> Type1;
typedef Pointer<&data_10487130, &data_10487158, &data_101cdb68> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_101cdb58> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_101cdb48> Type4;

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

extern "C" bool fn_02c88a6c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
