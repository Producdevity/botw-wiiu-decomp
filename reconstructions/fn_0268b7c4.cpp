#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048c4ac;
extern "C" RuntimeTag data_1048c4b0;
extern "C" const RuntimeVTable data_10109e38;
extern "C" unsigned data_1048b788;
extern "C" RuntimeTag data_1048b78c;
extern "C" const RuntimeVTable data_10109e28;
extern "C" unsigned data_1048b5e0;
extern "C" RuntimeTag data_1048b5e4;
extern "C" const RuntimeVTable data_10109e18;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10109e08;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10109df8;

typedef Pointer<&data_1048c4ac, &data_1048c4b0, &data_10109e38> Type0;
typedef Pointer<&data_1048b788, &data_1048b78c, &data_10109e28> Type1;
typedef Pointer<&data_1048b5e0, &data_1048b5e4, &data_10109e18> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10109e08> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10109df8> Type4;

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

extern "C" bool fn_0268b7c4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
