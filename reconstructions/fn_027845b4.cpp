#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048cda0;
extern "C" RuntimeTag data_1048cda4;
extern "C" const RuntimeVTable data_1012bd6c;
extern "C" unsigned data_1048cd98;
extern "C" RuntimeTag data_1048cd9c;
extern "C" const RuntimeVTable data_1012bd5c;
extern "C" unsigned data_1048b82c;
extern "C" RuntimeTag data_1048b828;
extern "C" const RuntimeVTable data_1012bd4c;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1012bd3c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1012bd2c;

typedef Pointer<&data_1048cda0, &data_1048cda4, &data_1012bd6c> Type0;
typedef Pointer<&data_1048cd98, &data_1048cd9c, &data_1012bd5c> Type1;
typedef Pointer<&data_1048b82c, &data_1048b828, &data_1012bd4c> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1012bd3c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1012bd2c> Type4;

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

extern "C" bool fn_027845b4(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
