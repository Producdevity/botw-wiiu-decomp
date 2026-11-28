#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10489c2c;
extern "C" RuntimeTag data_10489c28;
extern "C" const RuntimeVTable data_10080a68;
extern "C" unsigned data_10487040;
extern "C" RuntimeTag data_1048703c;
extern "C" const RuntimeVTable data_10080a58;
extern "C" unsigned data_10487038;
extern "C" RuntimeTag data_10487034;
extern "C" const RuntimeVTable data_10080a48;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10080a38;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10080a28;

typedef Pointer<&data_10489c2c, &data_10489c28, &data_10080a68> Type0;
typedef Pointer<&data_10487040, &data_1048703c, &data_10080a58> Type1;
typedef Pointer<&data_10487038, &data_10487034, &data_10080a48> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10080a38> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10080a28> Type4;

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

extern "C" bool fn_023098bc(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
