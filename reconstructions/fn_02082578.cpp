#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10487048;
extern "C" RuntimeTag data_10487044;
extern "C" const RuntimeVTable data_1000f360;
extern "C" unsigned data_10487040;
extern "C" RuntimeTag data_1048703c;
extern "C" const RuntimeVTable data_1000f350;
extern "C" unsigned data_10487038;
extern "C" RuntimeTag data_10487034;
extern "C" const RuntimeVTable data_1000f340;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1000f330;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1000f320;

typedef Pointer<&data_10487048, &data_10487044, &data_1000f360> Type0;
typedef Pointer<&data_10487040, &data_1048703c, &data_1000f350> Type1;
typedef Pointer<&data_10487038, &data_10487034, &data_1000f340> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1000f330> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1000f320> Type4;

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

extern "C" bool fn_02082578(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
