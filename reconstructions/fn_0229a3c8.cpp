#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104894f0;
extern "C" RuntimeTag data_104894f4;
extern "C" const RuntimeVTable data_1006ea50;
extern "C" unsigned data_104894e8;
extern "C" RuntimeTag data_104894ec;
extern "C" const RuntimeVTable data_1006ea40;
extern "C" unsigned data_104894e0;
extern "C" RuntimeTag data_104894e4;
extern "C" const RuntimeVTable data_1006ea30;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1006ea20;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1006ea10;

typedef Pointer<&data_104894f0, &data_104894f4, &data_1006ea50> Type0;
typedef Pointer<&data_104894e8, &data_104894ec, &data_1006ea40> Type1;
typedef Pointer<&data_104894e0, &data_104894e4, &data_1006ea30> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1006ea20> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1006ea10> Type4;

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

extern "C" bool fn_0229a3c8(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
