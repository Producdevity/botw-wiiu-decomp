#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a0b4;
extern "C" RuntimeTag data_1048a0b8;
extern "C" const RuntimeVTable data_1008e7ec;
extern "C" unsigned data_1048a0ac;
extern "C" RuntimeTag data_1048a0b0;
extern "C" const RuntimeVTable data_1008e7dc;
extern "C" unsigned data_10487c38;
extern "C" RuntimeTag data_10487c3c;
extern "C" const RuntimeVTable data_1008e7cc;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1008e7bc;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1008e7ac;

typedef Pointer<&data_1048a0b4, &data_1048a0b8, &data_1008e7ec> Type0;
typedef Pointer<&data_1048a0ac, &data_1048a0b0, &data_1008e7dc> Type1;
typedef Pointer<&data_10487c38, &data_10487c3c, &data_1008e7cc> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1008e7bc> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1008e7ac> Type4;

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

extern "C" bool fn_0235d8b8(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
