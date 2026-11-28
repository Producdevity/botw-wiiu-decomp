#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048bab0;
extern "C" RuntimeTag data_1048bab4;
extern "C" const RuntimeVTable data_100e26a4;
extern "C" unsigned data_1048baa8;
extern "C" RuntimeTag data_1048baac;
extern "C" const RuntimeVTable data_100e2694;
extern "C" unsigned data_1048b8dc;
extern "C" RuntimeTag data_1048b8d8;
extern "C" const RuntimeVTable data_100e2674;
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;
extern "C" const RuntimeVTable data_100e2664;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100e2654;

typedef Pointer<&data_1048bab0, &data_1048bab4, &data_100e26a4> Type0;
typedef Pointer<&data_1048baa8, &data_1048baac, &data_100e2694> Type1;
typedef Pointer<&data_1048b8dc, &data_1048b8d8, &data_100e2674> Type2;
typedef Token<&data_10485ed8, &data_10486e88, &data_100e2664> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100e2654> Type4;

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

extern "C" bool fn_0256dd04(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
