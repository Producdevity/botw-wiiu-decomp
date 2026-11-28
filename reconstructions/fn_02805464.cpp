#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048d108;
extern "C" RuntimeTag data_1048d104;
extern "C" const RuntimeVTable data_1013a8bc;
extern "C" unsigned data_1048d0e0;
extern "C" RuntimeTag data_1048d0e4;
extern "C" const RuntimeVTable data_1013a89c;
extern "C" unsigned data_1048d0d8;
extern "C" RuntimeTag data_1048d0dc;
extern "C" const RuntimeVTable data_1013a88c;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1013a87c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1013a86c;

typedef Pointer<&data_1048d108, &data_1048d104, &data_1013a8bc> Type0;
typedef Pointer<&data_1048d0e0, &data_1048d0e4, &data_1013a89c> Type1;
typedef Pointer<&data_1048d0d8, &data_1048d0dc, &data_1013a88c> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1013a87c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1013a86c> Type4;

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

extern "C" bool fn_02805464(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
