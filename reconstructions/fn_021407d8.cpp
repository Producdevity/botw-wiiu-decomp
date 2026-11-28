#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10487c60;
extern "C" RuntimeTag data_10487c64;
extern "C" const RuntimeVTable data_1002b808;
extern "C" unsigned data_10487c40;
extern "C" RuntimeTag data_10487c44;
extern "C" const RuntimeVTable data_1002b7f8;
extern "C" unsigned data_10487c38;
extern "C" RuntimeTag data_10487c3c;
extern "C" const RuntimeVTable data_1002b7e8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1002b7d8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1002b7c8;

typedef Pointer<&data_10487c60, &data_10487c64, &data_1002b808> Type0;
typedef Pointer<&data_10487c40, &data_10487c44, &data_1002b7f8> Type1;
typedef Pointer<&data_10487c38, &data_10487c3c, &data_1002b7e8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1002b7d8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1002b7c8> Type4;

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

extern "C" bool fn_021407d8(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
