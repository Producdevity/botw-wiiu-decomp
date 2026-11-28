#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048aca4;
extern "C" RuntimeTag data_1048aca8;
extern "C" const RuntimeVTable data_100b2ac0;
extern "C" unsigned data_1048a114;
extern "C" RuntimeTag data_1048a118;
extern "C" const RuntimeVTable data_100b2ab0;
extern "C" unsigned data_1048a100;
extern "C" RuntimeTag data_1048a0fc;
extern "C" const RuntimeVTable data_100b2aa0;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100b2a90;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100b2a80;

typedef Pointer<&data_1048aca4, &data_1048aca8, &data_100b2ac0> Type0;
typedef Pointer<&data_1048a114, &data_1048a118, &data_100b2ab0> Type1;
typedef Pointer<&data_1048a100, &data_1048a0fc, &data_100b2aa0> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100b2a90> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100b2a80> Type4;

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

extern "C" bool fn_0242b570(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
