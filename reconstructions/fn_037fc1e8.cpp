#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10490bec;
extern "C" RuntimeTag data_10492658;
extern "C" const RuntimeVTable data_1032063c;
extern "C" unsigned data_10486f8c;
extern "C" RuntimeTag data_1049265c;
extern "C" const RuntimeVTable data_1032062c;
extern "C" unsigned data_104867c8;
extern "C" RuntimeTag data_1049160c;
extern "C" const RuntimeVTable data_1032061c;
extern "C" unsigned data_10485eec;
extern "C" RuntimeTag data_104868ec;
extern "C" const RuntimeVTable data_1032060c;
extern "C" unsigned data_10485ee8;
extern "C" RuntimeTag data_10486a8c;
extern "C" const RuntimeVTable data_103205fc;

typedef Pointer<&data_10490bec, &data_10492658, &data_1032063c> Type0;
typedef Pointer<&data_10486f8c, &data_1049265c, &data_1032062c> Type1;
typedef Pointer<&data_104867c8, &data_1049160c, &data_1032061c> Type2;
typedef Token<&data_10485eec, &data_104868ec, &data_1032060c> Type3;
typedef Token<&data_10485ee8, &data_10486a8c, &data_103205fc> Type4;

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

extern "C" bool fn_037fc1e8(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
