#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_1048740c;
extern "C" RuntimeTag data_1049737c;
extern "C" const RuntimeVTable data_10345040;
extern "C" unsigned data_10487408;
extern "C" RuntimeTag data_10497368;
extern "C" const RuntimeVTable data_10345030;
extern "C" unsigned data_10487404;
extern "C" RuntimeTag data_1049667c;
extern "C" const RuntimeVTable data_10345020;
extern "C" unsigned data_104873f8;
extern "C" RuntimeTag data_10495dd4;
extern "C" const RuntimeVTable data_10345010;
extern "C" unsigned data_10486300;
extern "C" RuntimeTag data_10495dac;
extern "C" const RuntimeVTable data_10345000;

typedef Pointer<&data_1048740c, &data_1049737c, &data_10345040> Type0;
typedef Pointer<&data_10487408, &data_10497368, &data_10345030> Type1;
typedef Pointer<&data_10487404, &data_1049667c, &data_10345020> Type2;
typedef Token<&data_104873f8, &data_10495dd4, &data_10345010> Type3;
typedef Token<&data_10486300, &data_10495dac, &data_10345000> Type4;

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

extern "C" bool fn_03967c38(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
