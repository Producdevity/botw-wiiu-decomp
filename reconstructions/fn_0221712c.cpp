#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104889d0;
extern "C" RuntimeTag data_104889d4;
extern "C" const RuntimeVTable data_10056e8c;
extern "C" unsigned data_104889c8;
extern "C" RuntimeTag data_104889cc;
extern "C" const RuntimeVTable data_10056e7c;
extern "C" unsigned data_10488978;
extern "C" RuntimeTag data_1048897c;
extern "C" const RuntimeVTable data_10056e6c;
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;
extern "C" const RuntimeVTable data_10056e5c;
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;
extern "C" const RuntimeVTable data_10056e4c;

typedef Pointer<&data_104889d0, &data_104889d4, &data_10056e8c> Type0;
typedef Pointer<&data_104889c8, &data_104889cc, &data_10056e7c> Type1;
typedef Pointer<&data_10488978, &data_1048897c, &data_10056e6c> Type2;
typedef Token<&data_10485ed4, &data_10486d3c, &data_10056e5c> Type3;
typedef Token<&data_10485ed0, &data_10486d38, &data_10056e4c> Type4;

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

extern "C" bool fn_0221712c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
