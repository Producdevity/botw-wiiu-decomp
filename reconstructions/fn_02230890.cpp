#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104882b0;
extern "C" RuntimeTag data_104882ac;
extern "C" const RuntimeVTable data_1005cb88;
extern "C" unsigned data_104882a8;
extern "C" RuntimeTag data_104882a4;
extern "C" const RuntimeVTable data_1005cb78;
extern "C" unsigned data_104882a0;
extern "C" RuntimeTag data_1048829c;
extern "C" const RuntimeVTable data_1005cb68;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_1005cb58;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_1005cb48;

typedef Pointer<&data_104882b0, &data_104882ac, &data_1005cb88> Type0;
typedef Pointer<&data_104882a8, &data_104882a4, &data_1005cb78> Type1;
typedef Pointer<&data_104882a0, &data_1048829c, &data_1005cb68> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_1005cb58> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_1005cb48> Type4;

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

extern "C" bool fn_02230890(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
