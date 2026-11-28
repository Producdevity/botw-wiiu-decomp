#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10487b18;
extern "C" RuntimeTag data_10487b1c;
extern "C" const RuntimeVTable data_1029ebbc;
extern "C" unsigned data_10487614;
extern "C" RuntimeTag data_10487618;
extern "C" const RuntimeVTable data_1029ebac;
extern "C" unsigned data_10486d78;
extern "C" RuntimeTag data_10486e2c;
extern "C" const RuntimeVTable data_1029eb9c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1029eb8c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1029eb7c;

typedef Pointer<&data_10487b18, &data_10487b1c, &data_1029ebbc> Type0;
typedef Pointer<&data_10487614, &data_10487618, &data_1029ebac> Type1;
typedef Pointer<&data_10486d78, &data_10486e2c, &data_1029eb9c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1029eb8c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1029eb7c> Type4;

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

extern "C" bool fn_0327fb44(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
