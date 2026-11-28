#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048c7c4;
extern "C" RuntimeTag data_1048c7c8;
extern "C" const RuntimeVTable data_101173b0;
extern "C" unsigned data_1048b2a8;
extern "C" RuntimeTag data_1048b2a4;
extern "C" const RuntimeVTable data_101173a0;
extern "C" unsigned data_1048b2a0;
extern "C" RuntimeTag data_1048b29c;
extern "C" const RuntimeVTable data_10117390;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10117380;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10117370;

typedef Pointer<&data_1048c7c4, &data_1048c7c8, &data_101173b0> Type0;
typedef Pointer<&data_1048b2a8, &data_1048b2a4, &data_101173a0> Type1;
typedef Pointer<&data_1048b2a0, &data_1048b29c, &data_10117390> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10117380> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10117370> Type4;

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

extern "C" bool fn_026e6d24(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
