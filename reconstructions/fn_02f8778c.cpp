#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10492040;
extern "C" RuntimeTag data_10492044;
extern "C" const RuntimeVTable data_10234bdc;
extern "C" unsigned data_10486708;
extern "C" RuntimeTag data_10486fec;
extern "C" const RuntimeVTable data_10234bcc;
extern "C" unsigned data_10486700;
extern "C" RuntimeTag data_10486f80;
extern "C" const RuntimeVTable data_10234bbc;
extern "C" unsigned data_104866fc;
extern "C" RuntimeTag data_10486f7c;
extern "C" const RuntimeVTable data_10234bac;
extern "C" unsigned data_104866f8;
extern "C" RuntimeTag data_10486f78;
extern "C" const RuntimeVTable data_10234b6c;

typedef Pointer<&data_10492040, &data_10492044, &data_10234bdc> Type0;
typedef Pointer<&data_10486708, &data_10486fec, &data_10234bcc> Type1;
typedef Pointer<&data_10486700, &data_10486f80, &data_10234bbc> Type2;
typedef Token<&data_104866fc, &data_10486f7c, &data_10234bac> Type3;
typedef Token<&data_104866f8, &data_10486f78, &data_10234b6c> Type4;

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

extern "C" bool fn_02f8778c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
