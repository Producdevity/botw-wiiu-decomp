#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048b224;
extern "C" RuntimeTag data_1048b228;
extern "C" const RuntimeVTable data_100de7b8;
extern "C" unsigned data_1048b21c;
extern "C" RuntimeTag data_1048b220;
extern "C" const RuntimeVTable data_100de7a8;
extern "C" unsigned data_1048b214;
extern "C" RuntimeTag data_1048b218;
extern "C" const RuntimeVTable data_100de798;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100de788;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100de778;

typedef Pointer<&data_1048b224, &data_1048b228, &data_100de7b8> Type0;
typedef Pointer<&data_1048b21c, &data_1048b220, &data_100de7a8> Type1;
typedef Pointer<&data_1048b214, &data_1048b218, &data_100de798> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100de788> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100de778> Type4;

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

extern "C" bool fn_0255a818(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
