#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048aa50;
extern "C" RuntimeTag data_1048aa54;
extern "C" const RuntimeVTable data_100abd60;
extern "C" unsigned data_1048aa48;
extern "C" RuntimeTag data_1048aa4c;
extern "C" const RuntimeVTable data_100abd50;
extern "C" unsigned data_104879ac;
extern "C" RuntimeTag data_104879a8;
extern "C" const RuntimeVTable data_100abd40;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100abd30;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100abd20;

typedef Pointer<&data_1048aa50, &data_1048aa54, &data_100abd60> Type0;
typedef Pointer<&data_1048aa48, &data_1048aa4c, &data_100abd50> Type1;
typedef Pointer<&data_104879ac, &data_104879a8, &data_100abd40> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100abd30> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100abd20> Type4;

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

extern "C" bool fn_024096d0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
