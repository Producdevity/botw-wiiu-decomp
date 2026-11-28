#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048d0e8;
extern "C" RuntimeTag data_1048d0ec;
extern "C" const RuntimeVTable data_1013b308;
extern "C" unsigned data_1048d0e0;
extern "C" RuntimeTag data_1048d0e4;
extern "C" const RuntimeVTable data_1013b2b8;
extern "C" unsigned data_1048d0d8;
extern "C" RuntimeTag data_1048d0dc;
extern "C" const RuntimeVTable data_1013b2a8;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1013b298;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1013b288;

typedef Pointer<&data_1048d0e8, &data_1048d0ec, &data_1013b308> Type0;
typedef Pointer<&data_1048d0e0, &data_1048d0e4, &data_1013b2b8> Type1;
typedef Pointer<&data_1048d0d8, &data_1048d0dc, &data_1013b2a8> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1013b298> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1013b288> Type4;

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

extern "C" bool fn_0280ba3c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
