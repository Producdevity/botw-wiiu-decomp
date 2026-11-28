#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048adf0;
extern "C" RuntimeTag data_1048adec;
extern "C" const RuntimeVTable data_100be060;
extern "C" unsigned data_104896a0;
extern "C" RuntimeTag data_104896a4;
extern "C" const RuntimeVTable data_100be050;
extern "C" unsigned data_10489698;
extern "C" RuntimeTag data_1048969c;
extern "C" const RuntimeVTable data_100be040;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100be030;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100be020;

typedef Pointer<&data_1048adf0, &data_1048adec, &data_100be060> Type0;
typedef Pointer<&data_104896a0, &data_104896a4, &data_100be050> Type1;
typedef Pointer<&data_10489698, &data_1048969c, &data_100be040> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100be030> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100be020> Type4;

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

extern "C" bool fn_0246cd14(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
