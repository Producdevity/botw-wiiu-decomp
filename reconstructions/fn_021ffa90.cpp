#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10488a6c;
extern "C" RuntimeTag data_10488a70;
extern "C" const RuntimeVTable data_100513d8;
extern "C" unsigned data_104888d4;
extern "C" RuntimeTag data_104888d8;
extern "C" const RuntimeVTable data_100513c8;
extern "C" unsigned data_104888cc;
extern "C" RuntimeTag data_104888d0;
extern "C" const RuntimeVTable data_100513b8;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100513a8;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10051398;

typedef Pointer<&data_10488a6c, &data_10488a70, &data_100513d8> Type0;
typedef Pointer<&data_104888d4, &data_104888d8, &data_100513c8> Type1;
typedef Pointer<&data_104888cc, &data_104888d0, &data_100513b8> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100513a8> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10051398> Type4;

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

extern "C" bool fn_021ffa90(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
