#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a9f0;
extern "C" RuntimeTag data_1048a9f4;
extern "C" const RuntimeVTable data_100ab058;
extern "C" unsigned data_1048982c;
extern "C" RuntimeTag data_10489830;
extern "C" const RuntimeVTable data_100ab048;
extern "C" unsigned data_10489824;
extern "C" RuntimeTag data_10489828;
extern "C" const RuntimeVTable data_100ab038;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100ab028;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100ab018;

typedef Pointer<&data_1048a9f0, &data_1048a9f4, &data_100ab058> Type0;
typedef Pointer<&data_1048982c, &data_10489830, &data_100ab048> Type1;
typedef Pointer<&data_10489824, &data_10489828, &data_100ab038> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100ab028> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100ab018> Type4;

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

extern "C" bool fn_02404648(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
