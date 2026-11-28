#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10490170;
extern "C" RuntimeTag data_1049064c;
extern "C" const RuntimeVTable data_101bdfac;
extern "C" unsigned data_1049016c;
extern "C" RuntimeTag data_10490644;
extern "C" const RuntimeVTable data_101bdf9c;
extern "C" unsigned data_10490160;
extern "C" RuntimeTag data_10490638;
extern "C" const RuntimeVTable data_101bdf8c;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_101bdf7c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_101bdf6c;

typedef Pointer<&data_10490170, &data_1049064c, &data_101bdfac> Type0;
typedef Pointer<&data_1049016c, &data_10490644, &data_101bdf9c> Type1;
typedef Pointer<&data_10490160, &data_10490638, &data_101bdf8c> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_101bdf7c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_101bdf6c> Type4;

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

extern "C" bool fn_02bfe6d0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
