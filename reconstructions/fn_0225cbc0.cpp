#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104890fc;
extern "C" RuntimeTag data_104890f8;
extern "C" const RuntimeVTable data_100641f8;
extern "C" unsigned data_10488d84;
extern "C" RuntimeTag data_10488d88;
extern "C" const RuntimeVTable data_100641e8;
extern "C" unsigned data_10488978;
extern "C" RuntimeTag data_1048897c;
extern "C" const RuntimeVTable data_100641d8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100641c8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100641b8;

typedef Pointer<&data_104890fc, &data_104890f8, &data_100641f8> Type0;
typedef Pointer<&data_10488d84, &data_10488d88, &data_100641e8> Type1;
typedef Pointer<&data_10488978, &data_1048897c, &data_100641d8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100641c8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100641b8> Type4;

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

extern "C" bool fn_0225cbc0(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
