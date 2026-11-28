#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048aaec;
extern "C" RuntimeTag data_1048aaf0;
extern "C" const RuntimeVTable data_100adee8;
extern "C" unsigned data_1048aad8;
extern "C" RuntimeTag data_1048aad4;
extern "C" const RuntimeVTable data_100aded8;
extern "C" unsigned data_104875b8;
extern "C" RuntimeTag data_104875bc;
extern "C" const RuntimeVTable data_100adec8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100adeb8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100adea8;

typedef Pointer<&data_1048aaec, &data_1048aaf0, &data_100adee8> Type0;
typedef Pointer<&data_1048aad8, &data_1048aad4, &data_100aded8> Type1;
typedef Pointer<&data_104875b8, &data_104875bc, &data_100adec8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100adeb8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100adea8> Type4;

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

extern "C" bool fn_02414590(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
