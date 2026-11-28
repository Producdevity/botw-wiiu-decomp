#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a6f4;
extern "C" RuntimeTag data_1048a6f8;
extern "C" const RuntimeVTable data_100a1290;
extern "C" unsigned data_104898e0;
extern "C" RuntimeTag data_104898dc;
extern "C" const RuntimeVTable data_100a1280;
extern "C" unsigned data_104898d4;
extern "C" RuntimeTag data_104898d8;
extern "C" const RuntimeVTable data_100a1270;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100a1260;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100a1250;

typedef Pointer<&data_1048a6f4, &data_1048a6f8, &data_100a1290> Type0;
typedef Pointer<&data_104898e0, &data_104898dc, &data_100a1280> Type1;
typedef Pointer<&data_104898d4, &data_104898d8, &data_100a1270> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100a1260> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100a1250> Type4;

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

extern "C" bool fn_023c3824(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
