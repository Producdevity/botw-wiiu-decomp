#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10487ec8;
extern "C" RuntimeTag data_10487ecc;
extern "C" const RuntimeVTable data_100319b0;
extern "C" unsigned data_1048710c;
extern "C" RuntimeTag data_10487110;
extern "C" const RuntimeVTable data_100319a0;
extern "C" unsigned data_10487104;
extern "C" RuntimeTag data_10487108;
extern "C" const RuntimeVTable data_10031990;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10031980;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10031970;

typedef Pointer<&data_10487ec8, &data_10487ecc, &data_100319b0> Type0;
typedef Pointer<&data_1048710c, &data_10487110, &data_100319a0> Type1;
typedef Pointer<&data_10487104, &data_10487108, &data_10031990> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10031980> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10031970> Type4;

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

extern "C" bool fn_0215fbc4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
