#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10488694;
extern "C" RuntimeTag data_10488698;
extern "C" const RuntimeVTable data_100476f8;
extern "C" unsigned data_10488688;
extern "C" RuntimeTag data_10488684;
extern "C" const RuntimeVTable data_100476e8;
extern "C" unsigned data_10488680;
extern "C" RuntimeTag data_1048867c;
extern "C" const RuntimeVTable data_100476d8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100476c8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100476b8;

typedef Pointer<&data_10488694, &data_10488698, &data_100476f8> Type0;
typedef Pointer<&data_10488688, &data_10488684, &data_100476e8> Type1;
typedef Pointer<&data_10488680, &data_1048867c, &data_100476d8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100476c8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100476b8> Type4;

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

extern "C" bool fn_021d698c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
