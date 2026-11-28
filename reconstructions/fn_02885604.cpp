#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048d858;
extern "C" RuntimeTag data_1048d85c;
extern "C" const RuntimeVTable data_1014d500;
extern "C" unsigned data_1048b558;
extern "C" RuntimeTag data_1048b55c;
extern "C" const RuntimeVTable data_1014d4f0;
extern "C" unsigned data_1048b490;
extern "C" RuntimeTag data_1048b494;
extern "C" const RuntimeVTable data_1014d4d0;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1014d4c0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1014d4b0;

typedef Pointer<&data_1048d858, &data_1048d85c, &data_1014d500> Type0;
typedef Pointer<&data_1048b558, &data_1048b55c, &data_1014d4f0> Type1;
typedef Pointer<&data_1048b490, &data_1048b494, &data_1014d4d0> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1014d4c0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1014d4b0> Type4;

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

extern "C" bool fn_02885604(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
