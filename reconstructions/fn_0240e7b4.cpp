#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048aaa0;
extern "C" RuntimeTag data_1048aa9c;
extern "C" const RuntimeVTable data_100acc08;
extern "C" unsigned data_1048aa8c;
extern "C" RuntimeTag data_1048aa90;
extern "C" const RuntimeVTable data_100acbf8;
extern "C" unsigned data_1048aa84;
extern "C" RuntimeTag data_1048aa88;
extern "C" const RuntimeVTable data_100acbe8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100acbd8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100acbc8;

typedef Pointer<&data_1048aaa0, &data_1048aa9c, &data_100acc08> Type0;
typedef Pointer<&data_1048aa8c, &data_1048aa90, &data_100acbf8> Type1;
typedef Pointer<&data_1048aa84, &data_1048aa88, &data_100acbe8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100acbd8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100acbc8> Type4;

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

extern "C" bool fn_0240e7b4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
