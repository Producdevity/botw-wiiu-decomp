#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048e160;
extern "C" RuntimeTag data_1048e164;
extern "C" const RuntimeVTable data_1016e5e0;
extern "C" unsigned data_1048e050;
extern "C" RuntimeTag data_1048e054;
extern "C" const RuntimeVTable data_1016e5d0;
extern "C" unsigned data_1048c4fc;
extern "C" RuntimeTag data_1048c500;
extern "C" const RuntimeVTable data_1016e5c0;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1016e5b0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1016e5a0;

typedef Pointer<&data_1048e160, &data_1048e164, &data_1016e5e0> Type0;
typedef Pointer<&data_1048e050, &data_1048e054, &data_1016e5d0> Type1;
typedef Pointer<&data_1048c4fc, &data_1048c500, &data_1016e5c0> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1016e5b0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1016e5a0> Type4;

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

extern "C" bool fn_02960e28(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
