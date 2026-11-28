#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104864c0;
extern "C" RuntimeTag data_104864c4;
extern "C" const RuntimeVTable data_10001870;
extern "C" unsigned data_104864b4;
extern "C" RuntimeTag data_104864b8;
extern "C" const RuntimeVTable data_10001860;
extern "C" unsigned data_1048643c;
extern "C" RuntimeTag data_104864b0;
extern "C" const RuntimeVTable data_10001850;
extern "C" unsigned data_1048624c;
extern "C" RuntimeTag data_104864ac;
extern "C" const RuntimeVTable data_10001830;
extern "C" unsigned data_1048623c;
extern "C" RuntimeTag data_104864a8;
extern "C" const RuntimeVTable data_10001810;

typedef Pointer<&data_104864c0, &data_104864c4, &data_10001870> Type0;
typedef Pointer<&data_104864b4, &data_104864b8, &data_10001860> Type1;
typedef Pointer<&data_1048643c, &data_104864b0, &data_10001850> Type2;
typedef Token<&data_1048624c, &data_104864ac, &data_10001830> Type3;
typedef Token<&data_1048623c, &data_104864a8, &data_10001810> Type4;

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

extern "C" bool fn_02004958(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
