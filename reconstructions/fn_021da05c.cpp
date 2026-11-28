#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104886dc;
extern "C" RuntimeTag data_104886e0;
extern "C" const RuntimeVTable data_10048830;
extern "C" unsigned data_104886d4;
extern "C" RuntimeTag data_104886d8;
extern "C" const RuntimeVTable data_10048820;
extern "C" unsigned data_10488680;
extern "C" RuntimeTag data_1048867c;
extern "C" const RuntimeVTable data_10048810;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10048800;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100487f0;

typedef Pointer<&data_104886dc, &data_104886e0, &data_10048830> Type0;
typedef Pointer<&data_104886d4, &data_104886d8, &data_10048820> Type1;
typedef Pointer<&data_10488680, &data_1048867c, &data_10048810> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10048800> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100487f0> Type4;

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

extern "C" bool fn_021da05c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
