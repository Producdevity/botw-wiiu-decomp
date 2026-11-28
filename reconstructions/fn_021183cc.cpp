#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10487a08;
extern "C" RuntimeTag data_10487a0c;
extern "C" const RuntimeVTable data_10025b60;
extern "C" unsigned data_10487a00;
extern "C" RuntimeTag data_10487a04;
extern "C" const RuntimeVTable data_10025b50;
extern "C" unsigned data_104879f8;
extern "C" RuntimeTag data_104879fc;
extern "C" const RuntimeVTable data_10025b40;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10025b30;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10025b20;

typedef Pointer<&data_10487a08, &data_10487a0c, &data_10025b60> Type0;
typedef Pointer<&data_10487a00, &data_10487a04, &data_10025b50> Type1;
typedef Pointer<&data_104879f8, &data_104879fc, &data_10025b40> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10025b30> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10025b20> Type4;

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

extern "C" bool fn_021183cc(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
