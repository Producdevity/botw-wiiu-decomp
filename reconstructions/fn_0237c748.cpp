#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048a284;
extern "C" RuntimeTag data_1048a280;
extern "C" const RuntimeVTable data_10093908;
extern "C" unsigned data_1048a27c;
extern "C" RuntimeTag data_1048a278;
extern "C" const RuntimeVTable data_100938f8;
extern "C" unsigned data_1048a274;
extern "C" RuntimeTag data_1048a270;
extern "C" const RuntimeVTable data_100938e8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100938d8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100938c8;

typedef Pointer<&data_1048a284, &data_1048a280, &data_10093908> Type0;
typedef Pointer<&data_1048a27c, &data_1048a278, &data_100938f8> Type1;
typedef Pointer<&data_1048a274, &data_1048a270, &data_100938e8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100938d8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100938c8> Type4;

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

extern "C" bool fn_0237c748(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
