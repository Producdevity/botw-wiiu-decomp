#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048824c;
extern "C" RuntimeTag data_10488250;
extern "C" const RuntimeVTable data_1003af90;
extern "C" unsigned data_10488244;
extern "C" RuntimeTag data_10488248;
extern "C" const RuntimeVTable data_1003af80;
extern "C" unsigned data_104879f8;
extern "C" RuntimeTag data_104879fc;
extern "C" const RuntimeVTable data_1003af70;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1003af50;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1003aed8;

typedef Pointer<&data_1048824c, &data_10488250, &data_1003af90> Type0;
typedef Pointer<&data_10488244, &data_10488248, &data_1003af80> Type1;
typedef Pointer<&data_104879f8, &data_104879fc, &data_1003af70> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1003af50> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1003aed8> Type4;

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

extern "C" bool fn_02191188(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
