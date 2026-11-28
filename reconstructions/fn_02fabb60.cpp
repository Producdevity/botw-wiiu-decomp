#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_104920e0;
extern "C" RuntimeTag data_104920e4;
extern "C" const RuntimeVTable data_1023f7dc;
extern "C" unsigned data_10486708;
extern "C" RuntimeTag data_10486fec;
extern "C" const RuntimeVTable data_1023f7cc;
extern "C" unsigned data_10486700;
extern "C" RuntimeTag data_10486f80;
extern "C" const RuntimeVTable data_1023f7bc;
extern "C" unsigned data_104866fc;
extern "C" RuntimeTag data_10486f7c;
extern "C" const RuntimeVTable data_1023f7ac;
extern "C" unsigned data_104866f8;
extern "C" RuntimeTag data_10486f78;
extern "C" const RuntimeVTable data_1023f76c;

typedef Pointer<&data_104920e0, &data_104920e4, &data_1023f7dc> Type0;
typedef Pointer<&data_10486708, &data_10486fec, &data_1023f7cc> Type1;
typedef Pointer<&data_10486700, &data_10486f80, &data_1023f7bc> Type2;
typedef Token<&data_104866fc, &data_10486f7c, &data_1023f7ac> Type3;
typedef Token<&data_104866f8, &data_10486f78, &data_1023f76c> Type4;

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

extern "C" bool fn_02fabb60(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
