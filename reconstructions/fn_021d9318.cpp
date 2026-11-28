#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104886cc;
extern "C" RuntimeTag data_104886d0;
extern "C" const RuntimeVTable data_100484b0;
extern "C" unsigned data_104886bc;
extern "C" RuntimeTag data_104886c0;
extern "C" const RuntimeVTable data_100484a0;
extern "C" unsigned data_10488680;
extern "C" RuntimeTag data_1048867c;
extern "C" const RuntimeVTable data_10048490;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10048480;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10048470;

typedef Pointer<&data_104886cc, &data_104886d0, &data_100484b0> Type0;
typedef Pointer<&data_104886bc, &data_104886c0, &data_100484a0> Type1;
typedef Pointer<&data_10488680, &data_1048867c, &data_10048490> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10048480> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10048470> Type4;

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

extern "C" bool fn_021d9318(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
