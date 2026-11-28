#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b790;
extern "C" RuntimeTag data_1048b794;
extern "C" const RuntimeVTable data_100d9300;
extern "C" unsigned data_1048b788;
extern "C" RuntimeTag data_1048b78c;
extern "C" const RuntimeVTable data_100d92f0;
extern "C" unsigned data_1048b5e0;
extern "C" RuntimeTag data_1048b5e4;
extern "C" const RuntimeVTable data_100d92e0;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100d92d0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100d92c0;

typedef Pointer<&data_1048b790, &data_1048b794, &data_100d9300> Type0;
typedef Pointer<&data_1048b788, &data_1048b78c, &data_100d92f0> Type1;
typedef Pointer<&data_1048b5e0, &data_1048b5e4, &data_100d92e0> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100d92d0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100d92c0> Type4;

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

extern "C" bool fn_0253c360(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
