#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048dba8;
extern "C" RuntimeTag data_1048dbac;
extern "C" const RuntimeVTable data_1015b558;
extern "C" unsigned data_1048b7c0;
extern "C" RuntimeTag data_1048b7c4;
extern "C" const RuntimeVTable data_1015b548;
extern "C" unsigned data_1048b520;
extern "C" RuntimeTag data_1048b524;
extern "C" const RuntimeVTable data_1015b538;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_1015b528;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1015b518;

typedef Pointer<&data_1048dba8, &data_1048dbac, &data_1015b558> Type0;
typedef Pointer<&data_1048b7c0, &data_1048b7c4, &data_1015b548> Type1;
typedef Pointer<&data_1048b520, &data_1048b524, &data_1015b538> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_1015b528> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1015b518> Type4;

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

extern "C" bool fn_028e567c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
