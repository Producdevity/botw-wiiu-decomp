#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104896a8;
extern "C" RuntimeTag data_104896ac;
extern "C" const RuntimeVTable data_1007242c;
extern "C" unsigned data_104896a0;
extern "C" RuntimeTag data_104896a4;
extern "C" const RuntimeVTable data_1007241c;
extern "C" unsigned data_10489698;
extern "C" RuntimeTag data_1048969c;
extern "C" const RuntimeVTable data_1007240c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_100723fc;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_100723ec;

typedef Pointer<&data_104896a8, &data_104896ac, &data_1007242c> Type0;
typedef Pointer<&data_104896a0, &data_104896a4, &data_1007241c> Type1;
typedef Pointer<&data_10489698, &data_1048969c, &data_1007240c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_100723fc> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_100723ec> Type4;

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

extern "C" bool fn_022ab974(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
