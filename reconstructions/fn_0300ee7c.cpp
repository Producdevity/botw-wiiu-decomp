#include "botw/runtime_tag_query.h"

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

extern "C" unsigned data_10491940;
extern "C" RuntimeTag data_10491944;
extern "C" const RuntimeVTable data_1024fde4;
extern "C" unsigned data_10486708;
extern "C" RuntimeTag data_10486fec;
extern "C" const RuntimeVTable data_1024fdd4;
extern "C" unsigned data_10486700;
extern "C" RuntimeTag data_10486f80;
extern "C" const RuntimeVTable data_1024fdc4;
extern "C" unsigned data_104866fc;
extern "C" RuntimeTag data_10486f7c;
extern "C" const RuntimeVTable data_1024fdb4;
extern "C" unsigned data_104866f8;
extern "C" RuntimeTag data_10486f78;
extern "C" const RuntimeVTable data_1024fd74;

typedef Pointer<&data_10491940, &data_10491944, &data_1024fde4> Type0;
typedef Pointer<&data_10486708, &data_10486fec, &data_1024fdd4> Type1;
typedef Pointer<&data_10486700, &data_10486f80, &data_1024fdc4> Type2;
typedef Token<&data_104866fc, &data_10486f7c, &data_1024fdb4> Type3;
typedef Token<&data_104866f8, &data_10486f78, &data_1024fd74> Type4;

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

extern "C" bool fn_0300ee7c(const void*, const RuntimeTag* other) {
    return other == Type0::get() ? 1u : level1(other) != 0;
}
