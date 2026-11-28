#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a110;
extern "C" RuntimeTag data_1048a10c;
extern "C" const RuntimeVTable data_1008f85c;
extern "C" unsigned data_104895e8;
extern "C" RuntimeTag data_104895ec;
extern "C" const RuntimeVTable data_1008f84c;
extern "C" unsigned data_104895e0;
extern "C" RuntimeTag data_104895e4;
extern "C" const RuntimeVTable data_1008f83c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1008f82c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1008f81c;

typedef Pointer<&data_1048a110, &data_1048a10c, &data_1008f85c> Type0;
typedef Pointer<&data_104895e8, &data_104895ec, &data_1008f84c> Type1;
typedef Pointer<&data_104895e0, &data_104895e4, &data_1008f83c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1008f82c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1008f81c> Type4;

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

extern "C" bool fn_02362854(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
