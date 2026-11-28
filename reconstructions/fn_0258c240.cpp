#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048bbe0;
extern "C" RuntimeTag data_1048bbe4;
extern "C" const RuntimeVTable data_100e6db0;
extern "C" unsigned data_1048bbd8;
extern "C" RuntimeTag data_1048bbdc;
extern "C" const RuntimeVTable data_100e6da0;
extern "C" unsigned data_1048b288;
extern "C" RuntimeTag data_1048b284;
extern "C" const RuntimeVTable data_100e6d90;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100e6d80;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100e6d70;

typedef Pointer<&data_1048bbe0, &data_1048bbe4, &data_100e6db0> Type0;
typedef Pointer<&data_1048bbd8, &data_1048bbdc, &data_100e6da0> Type1;
typedef Pointer<&data_1048b288, &data_1048b284, &data_100e6d90> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100e6d80> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100e6d70> Type4;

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

extern "C" bool fn_0258c240(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
