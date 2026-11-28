#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10488c38;
extern "C" RuntimeTag data_10488c3c;
extern "C" const RuntimeVTable data_10056060;
extern "C" unsigned data_10488c28;
extern "C" RuntimeTag data_10488c2c;
extern "C" const RuntimeVTable data_10056050;
extern "C" unsigned data_10487c80;
extern "C" RuntimeTag data_10487c84;
extern "C" const RuntimeVTable data_10056040;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10056030;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10056020;

typedef Pointer<&data_10488c38, &data_10488c3c, &data_10056060> Type0;
typedef Pointer<&data_10488c28, &data_10488c2c, &data_10056050> Type1;
typedef Pointer<&data_10487c80, &data_10487c84, &data_10056040> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10056030> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10056020> Type4;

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

extern "C" bool fn_02213930(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
