#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10486754;
extern "C" RuntimeTag data_10492180;
extern "C" const RuntimeVTable data_10259948;
extern "C" unsigned data_10486448;
extern "C" RuntimeTag data_1048b62c;
extern "C" const RuntimeVTable data_10259938;
extern "C" unsigned data_10486418;
extern "C" RuntimeTag data_1048b628;
extern "C" const RuntimeVTable data_10259928;
extern "C" unsigned data_10486218;
extern "C" RuntimeTag data_1048b624;
extern "C" const RuntimeVTable data_10259918;
extern "C" unsigned data_10486204;
extern "C" RuntimeTag data_1048b620;
extern "C" const RuntimeVTable data_10259908;

typedef Pointer<&data_10486754, &data_10492180, &data_10259948> Type0;
typedef Pointer<&data_10486448, &data_1048b62c, &data_10259938> Type1;
typedef Pointer<&data_10486418, &data_1048b628, &data_10259928> Type2;
typedef Token<&data_10486218, &data_1048b624, &data_10259918> Type3;
typedef Token<&data_10486204, &data_1048b620, &data_10259908> Type4;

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

extern "C" bool fn_03045f60(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
