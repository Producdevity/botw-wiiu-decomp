#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104872fc;
extern "C" RuntimeTag data_10487300;
extern "C" const RuntimeVTable data_10015cac;
extern "C" unsigned data_104872f4;
extern "C" RuntimeTag data_104872f8;
extern "C" const RuntimeVTable data_10015c9c;
extern "C" unsigned data_10486f4c;
extern "C" RuntimeTag data_10486f50;
extern "C" const RuntimeVTable data_10015c8c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10015c7c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10015c6c;

typedef Pointer<&data_104872fc, &data_10487300, &data_10015cac> Type0;
typedef Pointer<&data_104872f4, &data_104872f8, &data_10015c9c> Type1;
typedef Pointer<&data_10486f4c, &data_10486f50, &data_10015c8c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10015c7c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10015c6c> Type4;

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

extern "C" bool fn_020bc024(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
