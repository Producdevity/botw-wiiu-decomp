#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048c2cc;
extern "C" RuntimeTag data_1048c2d0;
extern "C" const RuntimeVTable data_10103a6c;
extern "C" unsigned data_1048c2c4;
extern "C" RuntimeTag data_1048c2c8;
extern "C" const RuntimeVTable data_10103a5c;
extern "C" unsigned data_1048c2bc;
extern "C" RuntimeTag data_1048c2c0;
extern "C" const RuntimeVTable data_10103a2c;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_10103a1c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10103a0c;

typedef Pointer<&data_1048c2cc, &data_1048c2d0, &data_10103a6c> Type0;
typedef Pointer<&data_1048c2c4, &data_1048c2c8, &data_10103a5c> Type1;
typedef Pointer<&data_1048c2bc, &data_1048c2c0, &data_10103a2c> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_10103a1c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10103a0c> Type4;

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

extern "C" bool fn_02664780(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
