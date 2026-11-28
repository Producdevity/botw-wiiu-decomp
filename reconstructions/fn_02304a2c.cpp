#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10489b98;
extern "C" RuntimeTag data_10489b9c;
extern "C" const RuntimeVTable data_1007ef10;
extern "C" unsigned data_10489b8c;
extern "C" RuntimeTag data_10489b88;
extern "C" const RuntimeVTable data_1007ef00;
extern "C" unsigned data_10489b84;
extern "C" RuntimeTag data_10489b80;
extern "C" const RuntimeVTable data_1007eef0;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1007eee0;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1007eed0;

typedef Pointer<&data_10489b98, &data_10489b9c, &data_1007ef10> Type0;
typedef Pointer<&data_10489b8c, &data_10489b88, &data_1007ef00> Type1;
typedef Pointer<&data_10489b84, &data_10489b80, &data_1007eef0> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1007eee0> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1007eed0> Type4;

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

extern "C" bool fn_02304a2c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
