#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048d370;
extern "C" RuntimeTag data_1048d374;
extern "C" const RuntimeVTable data_1013e814;
extern "C" unsigned data_1048d0f8;
extern "C" RuntimeTag data_1048d0fc;
extern "C" const RuntimeVTable data_1013e7c4;
extern "C" unsigned data_104892c8;
extern "C" RuntimeTag data_1048b1fc;
extern "C" const RuntimeVTable data_1013e76c;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1013e75c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1013e74c;

typedef Pointer<&data_1048d370, &data_1048d374, &data_1013e814> Type0;
typedef Pointer<&data_1048d0f8, &data_1048d0fc, &data_1013e7c4> Type1;
typedef Pointer<&data_104892c8, &data_1048b1fc, &data_1013e76c> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1013e75c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1013e74c> Type4;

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

extern "C" bool fn_02820a4c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
