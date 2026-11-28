#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048beb4;
extern "C" RuntimeTag data_1048beb8;
extern "C" const RuntimeVTable data_100f3dc4;
extern "C" unsigned data_1048beac;
extern "C" RuntimeTag data_1048beb0;
extern "C" const RuntimeVTable data_100f3db4;
extern "C" unsigned data_1048bea4;
extern "C" RuntimeTag data_1048bea8;
extern "C" const RuntimeVTable data_100f3da4;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100f3d94;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100f3d84;

typedef Pointer<&data_1048beb4, &data_1048beb8, &data_100f3dc4> Type0;
typedef Pointer<&data_1048beac, &data_1048beb0, &data_100f3db4> Type1;
typedef Pointer<&data_1048bea4, &data_1048bea8, &data_100f3da4> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100f3d94> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100f3d84> Type4;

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

extern "C" bool fn_025fd0ac(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
